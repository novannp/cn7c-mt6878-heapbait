# Simulator heap DA2 (miniheap)

- `heap_sim.py` — skenario klasik (overflow adjacent, patch malloc consume). Jalankan: `python heap_sim.py`
- `scenarios_sla.py` — skenario wrap/sla (mengimpor engine di `exploits/sla_xml/sim/heap_sim.py`). Jalankan: `python scenarios_sla.py`

Kanonik alamat DPC: `cb` = `0x40090038`, struct `get_cmd_dpc()` = `0x40090030`, `ptr` target free-write = `0x40090028` (`ptr+0x10` → cb).