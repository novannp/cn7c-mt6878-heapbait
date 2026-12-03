#!/usr/bin/env python3
"""CN7c flash window: scatter + DA + auth, colored log, download via antumbra.

No exploit path. Preloader mode. Auth file is optional in the form and required
by the phone when DAA/SLA is on.
"""

from __future__ import annotations

import queue
import re
import subprocess
import threading
import tkinter as tk
import xml.etree.ElementTree as ET
from dataclasses import dataclass
from pathlib import Path
from tkinter import filedialog, messagebox, ttk

import customtkinter as ctk

BG = "#0b0c0f"
PANEL = "#14161c"
INK = "#f4f1ea"
MUTED = "#8d8a84"
LINE = "#2a2e36"
ACCENT = "#d6ff4a"
ACCENT_INK = "#14160c"
DANGER = "#ff5c6c"
MARK_ON = "☑"
MARK_OFF = "☐"

HUB = Path(r"C:\CN7c\mt6878-cn7c")
DEFAULT_DA = Path(
    r"C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\download_agent\DA_BR.bin"
)
DEFAULT_SCATTER = Path(
    r"C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\MT6878_Android_scatter.xml"
)
DEFAULT_ANTUMBRA = Path(r"C:\CN7c\penumbra\antumbra.exe")
ALT_ANTUMBRA = HUB / r"penumbra\target\debug\antumbra.exe"


@dataclass
class Part:
    name: str
    file_name: str
    size: str
    region: str
    is_download: bool
    image: Path | None = None


def parse_scatter(path: Path) -> tuple[str, list[Part]]:
    text = path.read_text(encoding="utf-8", errors="replace")
    if text.lstrip().startswith("<"):
        return _parse_xml(text)
    return _parse_txt(text)


def _parse_xml(text: str) -> tuple[str, list[Part]]:
    root = ET.fromstring(text)
    platform = root.findtext(".//platform") or ""
    project = root.findtext(".//project") or ""
    parts: list[Part] = []
    for node in root.iter("partition_index"):
        name = (node.findtext("partition_name") or "").strip()
        if not name:
            continue
        parts.append(
            Part(
                name=name,
                file_name=(node.findtext("file_name") or "").strip(),
                size=(node.findtext("partition_size") or "").strip(),
                region=(node.findtext("region") or "").strip(),
                is_download=(node.findtext("is_download") or "").strip().lower() == "true",
            )
        )
    return f"{platform}  {project}".strip(), parts


def _parse_txt(text: str) -> tuple[str, list[Part]]:
    platform = _field(text, "platform")
    project = _field(text, "project")
    parts: list[Part] = []
    chunks = re.split(r"\n\s*- partition_index:", text)
    for chunk in chunks[1:]:
        name = _field(chunk, "partition_name")
        if not name:
            continue
        parts.append(
            Part(
                name=name,
                file_name=_field(chunk, "file_name"),
                size=_field(chunk, "partition_size"),
                region=_field(chunk, "region"),
                is_download=_field(chunk, "is_download").lower() == "true",
            )
        )
    return f"{platform}  {project}".strip(), parts


def _field(block: str, key: str) -> str:
    match = re.search(rf"^\s*{re.escape(key)}:\s*(.*)$", block, re.M)
    return match.group(1).strip() if match else ""


class FlashApp(ctk.CTk):
    def __init__(self) -> None:
        ctk.set_appearance_mode("dark")
        super().__init__(fg_color=BG)
        self.title("CN7c Flash")
        self.geometry("1180x760")
        self.minsize(1020, 680)
        self.parts: list[Part] = []
        self.scatter_dir = DEFAULT_SCATTER.parent
        self.log_q: queue.Queue[tuple[str, str]] = queue.Queue()
        self.proc: subprocess.Popen[str] | None = None
        self.stop_flag = False
        self._build()
        self.after(80, self._drain_log)
        self.protocol("WM_DELETE_WINDOW", self._on_close)

    def _build(self) -> None:
        style = ttk.Style(self)
        style.theme_use("clam")
        style.configure(
            "Flash.Treeview",
            background="#101218",
            fieldbackground="#101218",
            foreground=INK,
            borderwidth=0,
            rowheight=28,
            font=("Segoe UI", 10),
        )
        style.configure(
            "Flash.Treeview.Heading",
            background="#1c1f27",
            foreground=MUTED,
            borderwidth=0,
            font=("Segoe UI", 9),
        )
        style.map("Flash.Treeview", background=[("selected", "#2a3314")], foreground=[("selected", ACCENT)])
        style.layout("Flash.Treeview", [("Treeview.treearea", {"sticky": "nswe"})])

        top = ctk.CTkFrame(self, fg_color=BG, height=64)
        top.pack(fill="x", padx=22, pady=(18, 8))
        ctk.CTkLabel(top, text="CN7c", font=("Segoe UI", 22, "bold"), text_color=INK).pack(side="left")
        ctk.CTkLabel(top, text="Flash", font=("Segoe UI", 22), text_color=MUTED).pack(side="left", padx=(8, 0))
        ctk.CTkLabel(
            top,
            text="preloader",
            font=("Segoe UI", 12),
            text_color=ACCENT_INK,
            fg_color=ACCENT,
            corner_radius=10,
            padx=10,
            pady=2,
        ).pack(side="left", padx=16)

        body = ctk.CTkFrame(self, fg_color=BG)
        body.pack(fill="both", expand=True, padx=22, pady=(0, 18))
        body.grid_columnconfigure(1, weight=1)
        body.grid_rowconfigure(0, weight=1)

        rail = ctk.CTkFrame(body, fg_color=PANEL, corner_radius=18, width=340)
        rail.grid(row=0, column=0, sticky="nsew", padx=(0, 14))
        rail.grid_propagate(False)

        ctk.CTkLabel(rail, text="BERKAS", font=("Segoe UI", 11), text_color=MUTED).pack(anchor="w", padx=18, pady=(18, 8))

        self.scatter_var = tk.StringVar(value=str(DEFAULT_SCATTER) if DEFAULT_SCATTER.exists() else "")
        self.da_var = tk.StringVar(value=str(DEFAULT_DA) if DEFAULT_DA.exists() else "")
        self.auth_var = tk.StringVar()
        self.pl_var = tk.StringVar()
        ant = DEFAULT_ANTUMBRA if DEFAULT_ANTUMBRA.exists() else ALT_ANTUMBRA
        self.ant_var = tk.StringVar(value=str(ant) if ant.exists() else str(DEFAULT_ANTUMBRA))
        self.meta_var = tk.StringVar(value="Belum ada scatter")

        self._file_row(rail, "Scatter", self.scatter_var, self._pick_scatter, "xml atau txt")
        self._file_row(rail, "Download agent", self.da_var, lambda: self._pick(self.da_var, "DA"), "boleh kosong")
        self._file_row(rail, "Auth", self.auth_var, lambda: self._pick(self.auth_var, "Auth"), "boleh kosong")
        self._file_row(rail, "Preloader", self.pl_var, lambda: self._pick(self.pl_var, "Preloader"), "boleh kosong")
        self._file_row(rail, "Antumbra", self.ant_var, lambda: self._pick(self.ant_var, "antumbra.exe"), "antumbra.exe")

        ctk.CTkLabel(rail, textvariable=self.meta_var, font=("Segoe UI", 12), text_color=INK, wraplength=290, justify="left").pack(
            anchor="w", padx=18, pady=(12, 4)
        )

        ctk.CTkLabel(rail, text="SAMBUNGAN", font=("Segoe UI", 11), text_color=MUTED).pack(anchor="w", padx=18, pady=(8, 4))
        self.backend_var = tk.StringVar(value="serial")
        ctk.CTkOptionMenu(
            rail,
            variable=self.backend_var,
            values=["auto", "serial", "usb", "libusb"],
            height=34,
            corner_radius=10,
            fg_color="#22262f",
            button_color="#2c313c",
            button_hover_color="#3a404c",
            dropdown_fg_color="#16181d",
            text_color=INK,
        ).pack(fill="x", padx=18, pady=(0, 4))
        ctk.CTkLabel(
            rail,
            text="auto mencoba semua. serial = COM VCOM. usb / libusb = langsung ke perangkat.",
            font=("Segoe UI", 10),
            text_color=MUTED,
            wraplength=290,
            justify="left",
        ).pack(anchor="w", padx=18, pady=(0, 6))

        ctk.CTkButton(
            rail,
            text="Download",
            command=self._start,
            height=42,
            corner_radius=12,
            fg_color=ACCENT,
            hover_color="#e4ff7a",
            text_color=ACCENT_INK,
            font=("Segoe UI", 14, "bold"),
        ).pack(fill="x", padx=18, pady=(8, 6))
        row = ctk.CTkFrame(rail, fg_color="transparent")
        row.pack(fill="x", padx=18, pady=(0, 16))
        row.grid_columnconfigure((0, 1), weight=1)
        ctk.CTkButton(
            row,
            text="Stop",
            command=self._stop,
            height=36,
            corner_radius=12,
            fg_color="transparent",
            border_width=1,
            border_color=DANGER,
            text_color=DANGER,
            hover_color="#2a1216",
        ).grid(row=0, column=0, sticky="ew", padx=(0, 6))
        ctk.CTkButton(
            row,
            text="Ganti image",
            command=self._pick_image,
            height=36,
            corner_radius=12,
            fg_color="#22262f",
            hover_color="#2c313c",
            text_color=INK,
        ).grid(row=0, column=1, sticky="ew", padx=(6, 0))

        stage = ctk.CTkFrame(body, fg_color=BG)
        stage.grid(row=0, column=1, sticky="nsew")
        stage.grid_rowconfigure(0, weight=3)
        stage.grid_rowconfigure(1, weight=2)
        stage.grid_columnconfigure(0, weight=1)

        table_card = ctk.CTkFrame(stage, fg_color=PANEL, corner_radius=18)
        table_card.grid(row=0, column=0, sticky="nsew", pady=(0, 12))
        table_card.grid_rowconfigure(1, weight=1)
        table_card.grid_columnconfigure(0, weight=1)
        ctk.CTkLabel(table_card, text="PARTISI", font=("Segoe UI", 11), text_color=MUTED).grid(
            row=0, column=0, sticky="w", padx=16, pady=(14, 6)
        )

        cols = ("use", "name", "file", "size", "region", "image")
        self.tree = ttk.Treeview(table_card, columns=cols, show="headings", selectmode="browse", style="Flash.Treeview")
        headings = {
            "use": "",
            "name": "Partisi",
            "file": "File",
            "size": "Ukuran",
            "region": "Region",
            "image": "Image",
        }
        widths = {"use": 36, "name": 150, "file": 180, "size": 88, "region": 110, "image": 240}
        for col in cols:
            self.tree.heading(col, text=headings[col])
            anchor = "center" if col == "use" else "w"
            self.tree.column(col, width=widths[col], anchor=anchor, stretch=col == "image")
        self.tree.grid(row=1, column=0, sticky="nsew", padx=(12, 0), pady=(0, 12))
        scroll = ttk.Scrollbar(table_card, orient="vertical", command=self.tree.yview)
        scroll.grid(row=1, column=1, sticky="ns", pady=(0, 12), padx=(0, 8))
        self.tree.configure(yscrollcommand=scroll.set)
        self.tree.tag_configure("on", foreground=ACCENT)
        self.tree.tag_configure("off", foreground=MUTED)
        self.tree.bind("<Button-1>", self._on_tree_click)

        log_card = ctk.CTkFrame(stage, fg_color=PANEL, corner_radius=18)
        log_card.grid(row=1, column=0, sticky="nsew")
        log_card.grid_rowconfigure(1, weight=1)
        log_card.grid_columnconfigure(0, weight=1)
        ctk.CTkLabel(log_card, text="LOG", font=("Segoe UI", 11), text_color=MUTED).grid(
            row=0, column=0, sticky="w", padx=16, pady=(12, 0)
        )
        self.log = ctk.CTkTextbox(
            log_card,
            fg_color="#0e1014",
            text_color=INK,
            font=("Cascadia Mono", 12),
            corner_radius=12,
            border_width=0,
            wrap="word",
        )
        self.log.grid(row=1, column=0, sticky="nsew", padx=12, pady=12)
        self.log.tag_config("ok", foreground="#b6f25c")
        self.log.tag_config("err", foreground=DANGER)
        self.log.tag_config("warn", foreground="#ffc46b")
        self.log.tag_config("info", foreground="#9ecbff")
        self.log.tag_config("dim", foreground=MUTED)
        self._write("info", "Siap. Scatter, DA, auth, dan preloader boleh dikosongkan.")
        self._write("dim", "HP mati, colok USB, lalu Download. Klik kolom kiri untuk centang.")

        if self.scatter_var.get():
            self._load_scatter(Path(self.scatter_var.get()))

    def _file_row(self, parent, label: str, var: tk.StringVar, cmd, hint: str) -> None:
        block = ctk.CTkFrame(parent, fg_color="transparent")
        block.pack(fill="x", padx=18, pady=4)
        ctk.CTkLabel(block, text=label, font=("Segoe UI", 12), text_color=INK).pack(anchor="w")
        ctk.CTkLabel(block, text=hint, font=("Segoe UI", 10), text_color=MUTED).pack(anchor="w")
        line = ctk.CTkFrame(block, fg_color="transparent")
        line.pack(fill="x", pady=(4, 0))
        ctk.CTkEntry(
            line,
            textvariable=var,
            height=34,
            corner_radius=10,
            border_color=LINE,
            fg_color="#0e1014",
            text_color=INK,
        ).pack(side="left", fill="x", expand=True)
        ctk.CTkButton(
            line,
            text="Pilih",
            width=64,
            height=34,
            corner_radius=10,
            fg_color="#22262f",
            hover_color="#2c313c",
            text_color=INK,
            command=cmd,
        ).pack(side="left", padx=(8, 0))

    def _pick(self, var: tk.StringVar, title: str) -> None:
        path = filedialog.askopenfilename(title=title)
        if path:
            var.set(path)

    def _pick_scatter(self) -> None:
        path = filedialog.askopenfilename(
            title="Scatter",
            filetypes=[("Scatter", "*.xml *.txt"), ("All", "*.*")],
        )
        if not path:
            return
        self.scatter_var.set(path)
        self._load_scatter(Path(path))

    def _load_scatter(self, path: Path) -> None:
        try:
            meta, parts = parse_scatter(path)
        except (OSError, ET.ParseError, ValueError) as exc:
            messagebox.showerror("Scatter", str(exc))
            return
        self.scatter_dir = path.parent
        self.parts = parts
        for item in self.tree.get_children():
            self.tree.delete(item)
        ready = 0
        for part in parts:
            image = self.scatter_dir / part.file_name if part.file_name and part.file_name != "NONE" else None
            if image and not image.exists():
                image = None
            part.image = image
            if image:
                ready += 1
            on = bool(part.is_download and image)
            self.tree.insert(
                "",
                "end",
                tags=("on" if on else "off",),
                values=(
                    MARK_ON if on else MARK_OFF,
                    part.name,
                    part.file_name or "—",
                    part.size or "—",
                    part.region or "—",
                    str(image) if image else "",
                ),
            )
        self.meta_var.set(f"{meta}   ·   {len(parts)} partisi   ·   {ready} image ada")
        self._write("ok", f"Scatter dimuat: {path.name} ({meta})")

    def _selected_index(self) -> int | None:
        sel = self.tree.selection()
        if not sel:
            focus = self.tree.focus()
            if not focus:
                return None
            sel = (focus,)
        return self.tree.index(sel[0])

    def _on_tree_click(self, event) -> None:
        if self.tree.identify_region(event.x, event.y) != "cell":
            return
        if self.tree.identify_column(event.x) != "#1":
            return
        row = self.tree.identify_row(event.y)
        if row:
            self._set_checked(row, self.tree.set(row, "use") != MARK_ON)

    def _set_checked(self, item: str, on: bool) -> None:
        vals = list(self.tree.item(item, "values"))
        vals[0] = MARK_ON if on else MARK_OFF
        self.tree.item(item, values=vals, tags=("on" if on else "off",))

    def _pick_image(self) -> None:
        idx = self._selected_index()
        if idx is None:
            messagebox.showinfo("Image", "Pilih satu baris partisi dulu.")
            return
        path = filedialog.askopenfilename(title="Image partisi")
        if not path:
            return
        item = self.tree.get_children()[idx]
        vals = list(self.tree.item(item, "values"))
        vals[5] = path
        vals[0] = MARK_ON
        self.tree.item(item, values=vals, tags=("on",))
        self.parts[idx].image = Path(path)

    def _checked(self) -> list[tuple[str, Path]]:
        jobs: list[tuple[str, Path]] = []
        for item, part in zip(self.tree.get_children(), self.parts):
            vals = self.tree.item(item, "values")
            if vals[0] != MARK_ON:
                continue
            image = Path(vals[5]) if vals[5] else None
            if image is None or not image.exists():
                self._write("warn", f"Lewati {part.name}: image tidak ada")
                continue
            jobs.append((part.name, image))
        return jobs

    def _start(self) -> None:
        if self.proc is not None:
            self._write("warn", "Masih berjalan.")
            return
        ant = Path(self.ant_var.get())
        if not ant.exists():
            messagebox.showerror("Antumbra", f"Tidak ketemu:\n{ant}")
            return
        jobs = self._checked()
        if not jobs:
            messagebox.showinfo("Download", "Tidak ada partisi tercentang yang punya image.")
            return
        da = self.da_var.get().strip()
        auth = self.auth_var.get().strip()
        if da and not Path(da).exists():
            self._write("warn", f"DA tidak ada, dilewati: {da}")
            da = ""
        if auth and not Path(auth).exists():
            self._write("warn", f"Auth tidak ada, dilewati: {auth}")
            auth = ""
        backend = self.backend_var.get().strip() or "auto"
        self.stop_flag = False
        threading.Thread(target=self._run, args=(ant, da, auth, backend, jobs), daemon=True).start()

    def _run(self, ant: Path, da: str, auth: str, backend: str, jobs: list[tuple[str, Path]]) -> None:
        self._write("info", f"Download {len(jobs)} partisi.")
        self._write(
            "warn",
            "Menunggu preloader baru. Cabut USB, matikan HP, klik tetap jalan, lalu colok tanpa tombol.",
        )
        for name, image in jobs:
            if self.stop_flag:
                self._write("warn", "Dihentikan.")
                break
            cmd = [str(ant), "-b", backend]
            if da:
                cmd.extend(["-d", da])
            if auth:
                cmd.extend(["-a", auth])
            pl = self.pl_var.get().strip()
            if pl:
                cmd.extend(["--pl", pl])
            cmd.extend(["download", name, str(image)])
            self._write("info", " ".join(cmd))
            try:
                self.proc = subprocess.Popen(
                    cmd,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT,
                    text=True,
                    encoding="utf-8",
                    errors="replace",
                )
            except OSError as exc:
                self._write("err", str(exc))
                self.proc = None
                return
            assert self.proc.stdout is not None
            for line in self.proc.stdout:
                self._write(self._tone(line), line.rstrip())
            code = self.proc.wait()
            self.proc = None
            if code != 0:
                self._write("err", f"{name} gagal (exit {code}). Berhenti.")
                return
            self._write("ok", f"{name} selesai.")
        else:
            self._write("ok", "Semua partisi tercentang selesai.")

    def _stop(self) -> None:
        self.stop_flag = True
        if self.proc is not None:
            self.proc.terminate()
            self._write("warn", "Stop diminta.")

    def _tone(self, line: str) -> str:
        low = line.lower()
        if any(w in low for w in ("error", "fail", "locked", "7024", "not found")):
            return "err"
        if any(w in low for w in ("warn", "skip")):
            return "warn"
        if any(w in low for w in ("ok", "okay", "complete", "success")):
            return "ok"
        return "dim"

    def _write(self, tag: str, text: str) -> None:
        self.log_q.put((tag, text))

    def _drain_log(self) -> None:
        try:
            while True:
                tag, text = self.log_q.get_nowait()
                self.log.insert("end", text + "\n", tag)
                self.log.see("end")
        except queue.Empty:
            pass
        self.after(80, self._drain_log)

    def _on_close(self) -> None:
        self._stop()
        self.destroy()


if __name__ == "__main__":
    FlashApp().mainloop()
