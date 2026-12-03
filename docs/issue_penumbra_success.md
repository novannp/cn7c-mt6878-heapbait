<!--
DRAFT - not filed upstream.

Suggested title: Recovered a bootlooping Tecno CN7c (MT6878): report and suggestions
Suggested label: none (blank issue)

Post with:
gh issue create -R shomykohai/penumbra --title "Recovered a bootlooping Tecno CN7c (MT6878): report and suggestions" --body-file docs/issue_penumbra_success.md
-->

Hi,

This is not a bug report. I want to share that I successfully completed the exploit and recovered a bootlooping **Tecno Camon 50 Pro 5G / 50 Ultra 5G** (**CN7c**, MediaTek **MT6878**, hw `0x1375`, DAA true, SLA false). The phone boots normally now.

I only wrote `vendor_boot_b`. I did not flash `preloader`/`lk`, and I did not erase `nvram`, `nvdata`, `nvcfg`, `protect1`, `protect2`, or `proinfo`.

The successful run used a stock signed DA (`MTK_DA_v6_2026-03-11 11:07:56`) and a T5/HeapBait-style path. The host log showed:

```text
Download_data end.
[Storage Write] storage total size: 67842 KB | write time: 801 ms
data fault: PC at 0x4000c888, FAR 0x1400000014000010
```

The DA faulted **after** the storage write, while tearing down the heap. The host reported a timeout, but the image had already been written.

**Context and AI disclosure:** I am a beginner in Android/MediaTek reverse engineering and flashing; I am a device owner learning as I go, not an experienced developer. I used an AI assistant (OpenCode + DeepSeek V4.1 Flash) for log analysis, code exploration, and drafting this issue. I ran the hardware tests and verified the recovery myself. I am not submitting AI-generated code. I understand that `CONTRIBUTING.md` says AI-generated contributions are not accepted; if this issue is unwelcome for that reason, please close it and I will respect that.

A few small suggestions from this recovery:

- Distinguish "write reached storage but the DA died during teardown/ACK" from "write failed", so a post-write crash does not look like a failed flash.
- A single-partition recovery mode that only allows an explicit partition list and refuses `preloader`/`lk` and critical NV partitions by default.
- Log the DA version, SHA-256, DA1/DA2 lengths, and hw code at startup, so wrong-DA/layout changes are obvious.
- Document the extension points for adding a new XML DA/T5 chain, so device-specific offsets do not need to live in core.

I can share sanitized logs, DA hashes, and exact command lines if useful. Thank you for Penumbra and for the work on the XML DA path.
