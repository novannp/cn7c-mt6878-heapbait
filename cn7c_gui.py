#!/usr/bin/env python3
"""CN7c / MT6878 T5 HeapBait recovery GUI.

Windows-only Tkinter wrapper around tooling/run_t5_tune.ps1.

The GUI deliberately keeps the recovery narrow:
- target partition is always vendor_boot_b (set by the PowerShell runner)
- preloader/lk and NV partitions are never touched by this wrapper
- the verified DA from da/stock/ is the default
- the known-good env values (idle 45 s, timeout 900 s, pad 0xBFF) are set

No third-party Python packages are required.
"""

from __future__ import annotations

import os
import queue
import shutil
import subprocess
import sys
import threading
from pathlib import Path
import tkinter as tk
from tkinter import filedialog, messagebox, ttk
from tkinter.scrolledtext import ScrolledText

HUB = Path(__file__).resolve().parent
RUNNER = HUB / "tooling" / "run_t5_tune.ps1"
LOGS_DIR = HUB / "logs"
VERIFIED_DA = HUB / "da" / "stock" / "DA_BR_CN7c_success_2026-03-11.bin"
FALLBACK_DA = Path(
    r"C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin"
)
DEFAULT_IMG = Path(r"C:\CN7c\UNTUK_TEKNISI\vendor_boot_STOCK_16.3.0.160SP03.img")

POWERSHELL = shutil.which("pwsh") or shutil.which("powershell") or "powershell.exe"
CREATE_NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)
CREATE_NEW_CONSOLE = getattr(subprocess, "CREATE_NEW_CONSOLE", 0)
CREATE_NEW_PROCESS_GROUP = getattr(subprocess, "CREATE_NEW_PROCESS_GROUP", 0)

SUCCESS_MARKERS = ("Download_data end", "[Storage Write]", "FLASH OK")
FAULT_HINT = "data fault"


class Cn7cGui:
    def __init__(self, root: tk.Tk) -> None:
        self.root = root
        self.proc: subprocess.Popen[str] | None = None
        self.reader_thread: threading.Thread | None = None
        self.events: queue.Queue[tuple[str, object]] = queue.Queue()
        self.user_stopped = False
        self.running = False
        self.closing = False

        self.root.title("CN7c / MT6878 - T5 HeapBait Recovery")
        self.root.geometry("1000x780")
        self.root.minsize(860, 640)
        self.root.protocol("WM_DELETE_WINDOW", self._on_close)

        try:
            ttk.Style(root).theme_use("clam")
        except tk.TclError:
            pass

        self._build_ui()
        self.root.after(100, self._drain_events)

    # ------------------------------------------------------------------ UI
    def _build_ui(self) -> None:
        outer = ttk.Frame(self.root, padding=12)
        outer.pack(fill="both", expand=True)

        warning = tk.Label(
            outer,
            text=(
                "KHUSUS CN7c / MT6878  |  hanya vendor_boot_b  |  "
                "JANGAN flash preloader/lk, JANGAN hapus partisi NV"
            ),
            bg="#7f1d1d",
            fg="white",
            padx=10,
            pady=7,
            font=("Segoe UI", 9, "bold"),
        )
        warning.pack(fill="x", pady=(0, 10))

        paths = ttk.LabelFrame(outer, text="File", padding=10)
        paths.pack(fill="x", pady=(0, 8))
        paths.columnconfigure(1, weight=1)

        ttk.Label(paths, text="DA stock").grid(row=0, column=0, sticky="w", padx=(0, 8))
        self.da_var = tk.StringVar(
            value=str(VERIFIED_DA if VERIFIED_DA.is_file() else FALLBACK_DA)
        )
        ttk.Entry(paths, textvariable=self.da_var).grid(row=0, column=1, sticky="ew")
        ttk.Button(paths, text="Pilih...", command=self._browse_da).grid(
            row=0, column=2, padx=(8, 0)
        )

        ttk.Label(paths, text="Image").grid(
            row=1, column=0, sticky="w", padx=(0, 8), pady=(6, 0)
        )
        self.img_var = tk.StringVar(value=str(DEFAULT_IMG))
        ttk.Entry(paths, textvariable=self.img_var).grid(
            row=1, column=1, sticky="ew", pady=(6, 0)
        )
        ttk.Button(paths, text="Pilih...", command=self._browse_img).grid(
            row=1, column=2, padx=(8, 0), pady=(6, 0)
        )

        ttk.Label(
            paths,
            text=(
                "Default DA = DA stock yang sudah terbukti sukses. "
                "Image default = vendor_boot_b stock 64 MiB."
            ),
            foreground="#555555",
        ).grid(row=2, column=0, columnspan=3, sticky="w", pady=(6, 0))

        opts = ttk.LabelFrame(outer, text="Opsi T5", padding=10)
        opts.pack(fill="x", pady=(0, 8))

        self.ladder_var = tk.StringVar(value="50")
        self.maxruns_var = tk.StringVar(value="1")
        self.repair_f_var = tk.StringVar()
        self.fname_len_var = tk.StringVar()
        self.nodes_var = tk.StringVar()
        self.source_file_var = tk.StringVar()

        ttk.Label(opts, text="Ladder").grid(row=0, column=0, sticky="w")
        ttk.Entry(opts, textvariable=self.ladder_var, width=12).grid(
            row=0, column=1, sticky="w", padx=(6, 18)
        )
        ttk.Label(opts, text="Max runs").grid(row=0, column=2, sticky="w")
        ttk.Entry(opts, textvariable=self.maxruns_var, width=8).grid(
            row=0, column=3, sticky="w", padx=(6, 18)
        )
        ttk.Label(opts, text="Repair F (opsional)").grid(row=0, column=4, sticky="w")
        ttk.Entry(opts, textvariable=self.repair_f_var, width=14).grid(
            row=0, column=5, sticky="w", padx=(6, 0)
        )

        ttk.Label(opts, text="Fname len").grid(row=1, column=0, sticky="w", pady=(6, 0))
        ttk.Entry(opts, textvariable=self.fname_len_var, width=12).grid(
            row=1, column=1, sticky="w", padx=(6, 18), pady=(6, 0)
        )
        ttk.Label(opts, text="Nodes").grid(row=1, column=2, sticky="w", pady=(6, 0))
        ttk.Entry(opts, textvariable=self.nodes_var, width=8).grid(
            row=1, column=3, sticky="w", padx=(6, 18), pady=(6, 0)
        )
        ttk.Label(opts, text="Source file (opsional)").grid(
            row=1, column=4, sticky="w", pady=(6, 0)
        )
        ttk.Entry(opts, textvariable=self.source_file_var, width=14).grid(
            row=1, column=5, sticky="w", padx=(6, 0), pady=(6, 0)
        )

        checks = ttk.Frame(opts)
        checks.grid(row=2, column=0, columnspan=6, sticky="w", pady=(9, 0))
        self.probe_max_var = tk.BooleanVar(value=True)
        self.chain_loop_var = tk.BooleanVar(value=True)
        self.force_flash_var = tk.BooleanVar(value=True)
        self.no_xx_var = tk.BooleanVar(value=False)
        self.ref_var = tk.BooleanVar(value=False)
        self.oracle_var = tk.BooleanVar(value=False)
        for text, var in (
            ("ProbeMax", self.probe_max_var),
            ("ChainLoop", self.chain_loop_var),
            ("ForceFlash (tulis vendor_boot_b)", self.force_flash_var),
            ("NoXx (eksperimental)", self.no_xx_var),
            ("Ref", self.ref_var),
            ("Oracle", self.oracle_var),
        ):
            ttk.Checkbutton(checks, text=text, variable=var).pack(
                side="left", padx=(0, 14)
            )

        safety = ttk.LabelFrame(outer, text="Konfirmasi", padding=10)
        safety.pack(fill="x", pady=(0, 8))
        self.confirm_var = tk.BooleanVar(value=False)
        ttk.Checkbutton(
            safety,
            text=(
                "Saya paham ini eksperimental, hanya untuk CN7c/MT6878, "
                "dan hanya menulis vendor_boot_b."
            ),
            variable=self.confirm_var,
        ).pack(anchor="w")
        ttk.Label(
            safety,
            text=(
                "Defaults sukses: HEAPBAIT_WRITE_IDLE_SEC=45, "
                "HEAPBAIT_WRITE_TIMEOUT_SEC=900, HEAPBAIT_WRITE_PAD_LEN=0xBFF."
            ),
            foreground="#555555",
        ).pack(anchor="w", pady=(4, 0))

        actions = ttk.Frame(outer)
        actions.pack(fill="x", pady=(0, 8))
        self.start_btn = ttk.Button(actions, text="Mulai Recovery", command=self._start)
        self.start_btn.pack(side="left")
        self.stop_btn = ttk.Button(
            actions, text="Stop", command=self._stop, state="disabled"
        )
        self.stop_btn.pack(side="left", padx=(8, 0))
        ttk.Button(actions, text="Bersihkan Log", command=self._clear_log).pack(
            side="left", padx=(8, 0)
        )
        ttk.Button(actions, text="Buka Folder Log", command=self._open_logs).pack(
            side="left", padx=(8, 0)
        )

        self.progress = ttk.Progressbar(actions, mode="indeterminate", length=120)
        self.progress.pack(side="right", padx=(8, 0))
        self.status_var = tk.StringVar(value="Siap.")
        self.status_label = ttk.Label(
            actions, textvariable=self.status_var, foreground="#374151"
        )
        self.status_label.pack(side="right")

        log_frame = ttk.LabelFrame(outer, text="Log", padding=4)
        log_frame.pack(fill="both", expand=True)
        self.log = ScrolledText(
            log_frame,
            height=18,
            wrap="word",
            bg="#111827",
            fg="#e5e7eb",
            insertbackground="white",
            font=("Consolas", 9),
            state="disabled",
        )
        self.log.pack(fill="both", expand=True)

    # ------------------------------------------------------------- actions
    def _browse_da(self) -> None:
        path = filedialog.askopenfilename(
            title="Pilih DA stock",
            filetypes=[("DA binary", "*.bin"), ("All files", "*.*")],
            initialdir=str(Path(self.da_var.get()).parent)
            if Path(self.da_var.get()).parent.is_dir()
            else str(HUB),
        )
        if path:
            self.da_var.set(path)

    def _browse_img(self) -> None:
        path = filedialog.askopenfilename(
            title="Pilih image vendor_boot_b",
            filetypes=[("Image", "*.img"), ("All files", "*.*")],
            initialdir=str(Path(self.img_var.get()).parent)
            if Path(self.img_var.get()).parent.is_dir()
            else str(HUB),
        )
        if path:
            self.img_var.set(path)

    def _start(self) -> None:
        if self.running:
            return

        da = Path(self.da_var.get()).expanduser()
        img = Path(self.img_var.get()).expanduser()
        if not RUNNER.is_file():
            messagebox.showerror("Error", f"Runner tidak ditemukan:\n{RUNNER}")
            return
        if not da.is_file():
            messagebox.showerror("Error", f"DA tidak ditemukan:\n{da}")
            return
        if not img.is_file():
            messagebox.showerror("Error", f"Image tidak ditemukan:\n{img}")
            return
        if not self.confirm_var.get():
            messagebox.showwarning(
                "Konfirmasi",
                "Centang konfirmasi dulu: hanya CN7c/MT6878 dan hanya vendor_boot_b.",
            )
            return
        if not messagebox.askyesno(
            "Mulai recovery?",
            "GUI ini akan menjalankan alur T5 untuk menulis vendor_boot_b.\n\n"
            "Jangan flash preloader/lk. Jangan hapus partisi NV.\n"
            "Pastikan HP sudah di mode preloader (PID 2000).\n\n"
            "Lanjut?",
        ):
            return

        args = ["-Ladder", self.ladder_var.get().strip() or "50"]
        args += ["-MaxRuns", self.maxruns_var.get().strip() or "1"]
        if self.probe_max_var.get():
            args.append("-ProbeMax")
        if self.chain_loop_var.get():
            args.append("-ChainLoop")
        if self.force_flash_var.get():
            args.append("-ForceFlash")
        if self.no_xx_var.get():
            args.append("-NoXx")
        if self.ref_var.get():
            args.append("-Ref")
        if self.oracle_var.get():
            args.append("-Oracle")
        if self.repair_f_var.get().strip():
            args += ["-RepairFSize", self.repair_f_var.get().strip()]
        if self.fname_len_var.get().strip():
            args += ["-FnameLen", self.fname_len_var.get().strip()]
        if self.nodes_var.get().strip():
            args += ["-Nodes", self.nodes_var.get().strip()]
        if self.source_file_var.get().strip():
            args += ["-SourceFile", self.source_file_var.get().strip()]
        args += ["-Da", str(da), "-Img", str(img)]

        env = os.environ.copy()
        env["HEAPBAIT_WRITE_IDLE_SEC"] = "45"
        env["HEAPBAIT_WRITE_TIMEOUT_SEC"] = "900"
        env["HEAPBAIT_WRITE_PAD_LEN"] = "0xBFF"
        env["PYTHONUTF8"] = "1"

        cmd = [
            POWERSHELL,
            "-NoProfile",
            "-ExecutionPolicy",
            "Bypass",
            "-File",
            str(RUNNER),
            *args,
        ]

        self._clear_log()
        self._append("=" * 78)
        self._append("CN7c / MT6878 - T5 HeapBait Recovery GUI")
        self._append(f"DA    : {da}")
        self._append(f"Image : {img}")
        self._append(f"Cmd   : {subprocess.list2cmdline(cmd)}")
        self._append("=" * 78)

        self.user_stopped = False
        self.running = True
        self.start_btn.configure(state="disabled")
        self.stop_btn.configure(state="normal")
        self.status_var.set("Berjalan...")
        self.status_label.configure(foreground="#1d4ed8")
        self.progress.start(12)

        # antumbra chooses TUI when it has no console. Give PowerShell a hidden
        # console so antumbra stays in CLI mode and prints its native
        # "Waiting for MTK device..." line into the GUI log.
        startupinfo = None
        creationflags = CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP
        if os.name == "nt":
            startupinfo = subprocess.STARTUPINFO()
            startupinfo.dwFlags |= subprocess.STARTF_USESHOWWINDOW
            startupinfo.wShowWindow = subprocess.SW_HIDE
            creationflags = CREATE_NEW_CONSOLE | CREATE_NEW_PROCESS_GROUP

        try:
            self.proc = subprocess.Popen(
                cmd,
                cwd=str(HUB),
                env=env,
                stdin=subprocess.DEVNULL,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                text=True,
                encoding="utf-8",
                errors="replace",
                bufsize=1,
                startupinfo=startupinfo,
                creationflags=creationflags,
            )
        except Exception as exc:  # noqa: BLE001 - show the real failure in the UI
            self.running = False
            self.start_btn.configure(state="normal")
            self.stop_btn.configure(state="disabled")
            self.progress.stop()
            self.status_var.set("Gagal start.")
            self.status_label.configure(foreground="#b91c1c")
            messagebox.showerror("Gagal start", str(exc))
            return

        self.reader_thread = threading.Thread(
            target=self._reader, args=(self.proc,), daemon=True
        )
        self.reader_thread.start()

    def _reader(self, proc: subprocess.Popen[str]) -> None:
        try:
            if proc.stdout is not None:
                for line in proc.stdout:
                    self.events.put(("line", line.rstrip("\r\n")))
            self.events.put(("done", proc.wait()))
        except Exception as exc:  # noqa: BLE001 - report reader failures
            self.events.put(("line", f"[GUI] reader error: {exc}"))
            self.events.put(("done", -1))

    def _stop(self) -> None:
        if not self.proc or self.proc.poll() is not None:
            return
        self.user_stopped = True
        self._append("[GUI] Menghentikan proses...")
        self.status_var.set("Menghentikan...")
        self.status_label.configure(foreground="#b45309")
        try:
            subprocess.run(
                ["taskkill", "/PID", str(self.proc.pid), "/T", "/F"],
                capture_output=True,
                creationflags=CREATE_NO_WINDOW,
                check=False,
            )
        except Exception as exc:  # noqa: BLE001
            self._append(f"[GUI] taskkill gagal: {exc}")

    def _drain_events(self) -> None:
        if self.closing:
            return
        try:
            while True:
                kind, payload = self.events.get_nowait()
                if kind == "line":
                    self._append(str(payload))
                elif kind == "done":
                    self._finish(int(payload))
        except queue.Empty:
            pass
        self.root.after(100, self._drain_events)

    def _finish(self, returncode: int) -> None:
        self.running = False
        self.proc = None
        self.progress.stop()
        self.start_btn.configure(state="normal")
        self.stop_btn.configure(state="disabled")

        text = self.log.get("1.0", "end")
        wrote = all(marker in text for marker in ("Download_data end", "[Storage Write]"))
        has_fault = FAULT_HINT in text

        if self.user_stopped:
            self.status_var.set("Dihentikan.")
            self.status_label.configure(foreground="#b45309")
        elif wrote:
            extra = " (DA fault setelah write, itu normal)" if has_fault else ""
            self.status_var.set(f"SELESAI: write terkonfirmasi{extra}")
            self.status_label.configure(foreground="#15803d")
            messagebox.showinfo(
                "Selesai",
                "Write vendor_boot_b terkonfirmasi.\n\n"
                "Kalau ada fault setelah '[Storage Write]', itu terjadi saat "
                "teardown heap dan bukan berarti write gagal.",
            )
        elif returncode == 0:
            self.status_var.set("Selesai exit 0 - cek log.")
            self.status_label.configure(foreground="#15803d")
        else:
            self.status_var.set(f"Selesai dengan error (exit {returncode}) - cek log.")
            self.status_label.configure(foreground="#b91c1c")

    def _clear_log(self) -> None:
        if self.running:
            messagebox.showwarning("Log", "Stop dulu sebelum membersihkan log.")
            return
        self.log.configure(state="normal")
        self.log.delete("1.0", "end")
        self.log.configure(state="disabled")

    def _append(self, line: str) -> None:
        self.log.configure(state="normal")
        self.log.insert("end", line + "\n")
        self.log.see("end")
        self.log.configure(state="disabled")
        self._status_from_line(line)

    def _status_from_line(self, line: str) -> None:
        if not self.running:
            return
        if "Waiting for MTK device" in line:
            self.status_var.set("Antumbra: waiting for MTK device...")
            self.status_label.configure(foreground="#b45309")
        elif "Found MTK port" in line:
            self.status_var.set("Device MTK terdeteksi. Memproses...")
            self.status_label.configure(foreground="#1d4ed8")
        elif "inline flash" in line and "%" in line:
            self.status_var.set("Menulis vendor_boot_b...")
            self.status_label.configure(foreground="#1d4ed8")

    def _open_logs(self) -> None:
        LOGS_DIR.mkdir(parents=True, exist_ok=True)
        try:
            os.startfile(str(LOGS_DIR))  # type: ignore[attr-defined]
        except Exception:
            subprocess.Popen(["explorer", str(LOGS_DIR)])

    def _on_close(self) -> None:
        if self.running:
            if not messagebox.askyesno(
                "Keluar",
                "Proses masih berjalan. Hentikan proses dan keluar?",
            ):
                return
            self._stop()
        self.closing = True
        self.root.destroy()


def main() -> int:
    if os.name != "nt":
        print("GUI ini ditujukan untuk Windows (PowerShell + USB driver MTK).", file=sys.stderr)
    root = tk.Tk()
    Cn7cGui(root)
    root.mainloop()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
