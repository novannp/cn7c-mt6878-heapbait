# Download Agent (MT6878) catalog

| Location | Description |
|----------|-------------|
| `stock/` | Copy/hardlink of the DA from the CN7c SP Flash package (`DA_BR_CN7c_stock.bin`) - **post-patch** |
| `candidates/` | DAs from other devices / collections (GODLY, Xiaomi, prepatch, zip, auth) |
| `dumps/` | DA2/DA1 slices for RE (`da2_tecno*.bin`, etc.) |

## Build status (summary)

| File (candidates) | Note |
|-------------------|------|
| `DA_BR_PREPATCH_20240704.bin` | **Pre-patch** candidate - verify with `strings` + hw `0x1375` |
| `DA_BR.bin` / `GODLY_DA.bin` | Usually **post-patch** 2025 |
| `DA_BR_xiaomi.bin` | Post-patch (mtkclient issue reference) |
| `DA_BR.2025-01.bf65233e.bin` | Pre-patch? - often an **encrypted zip** |

Quick verification:

```powershell
xxd -l 32 candidates\DA_BR_....bin
strings candidates\DA_BR_....bin | Select-String MTK_DA_v6
```

The string `"Dest XML file name buffer overflow"` means the DA recognizes the overflow (classic HeapB8 is dead).
