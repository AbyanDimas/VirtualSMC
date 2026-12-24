# HP 14s-dq5xxx Patch Notes (v1.3.9-hp14s)

Branch: master (based on acidanthera/VirtualSMC ebea726).
Target: HP Laptop 14s-dq5xxx (Core i3-1215U, Board 8A1F, BIOS F.22), macOS Sonoma 14.8.9 (23J631).

## Custom patches on this fork

1. SMCBatteryManager 1.3.9 (commit 22f1f08): EC-glitch debounce on _STA/_BST/_PSR, removes AC fallback forcing ExternalConnected=true when ADP1 exists, reports per-cell voltage, rate-limits unchanged alarms, drains SMBus transactions within ~4 ms.
2. SMCProcessor 1.3.9 (HP14SRaplFix, commit 520e921):
   - Prevents concurrent SMC readers (e.g. Stats + HWMonitorSMC2 polling inside 500 ms) from hitting energyAfter == energyBefore and overwriting valid PC* wattage with 0.00 W. Holds last valid wattage until MSR energy advances (or >= 1000 ms real idle).
   - Fixes 32-bit MSR_*_ENERGY_STATUS wraparound using uint32_t subtraction.

## Live verification (internal EFI, 2026-12-24 13:26)

```text
SMCProcessor REL-139-2026-12-23   HP14SRaplFix = Yes
3x rapid 0.5 s polls:
  RAPL#1: PC0C 0.50 W    PCPR 4.5625 W
  RAPL#2: PC0C 2.1875 W  PCPR 5.921875 W
  RAPL#3: PC0C 5.40625 W PCPR 10.21875 W
Zero 0.00 W flicker; VirtualSMC NumIrqMissWithKeyStatOk = 0
```

SMCProcessor binary SHA-256: c36aa2ff5c8843786cce4e96fea95afa019159068b0c3469054cff21841bcdbc
SMCProcessor Info.plist SHA-256: 4027639a5d425011ee280ec5abd57e541f4073e4902b8d48a8aa219e46fb94ad

## Notes for future sessions

- TC0G / TC0J returning 0.0 are upstream constants in SMCProcessor.cpp; PC3C / PCEC returning 0.0 reflect unused DRAM energy MSRs on i3-1215U.
- Fan metadata (F0ID/F0Md/F0Mn/F0Mx/F0Tg) and TA0P/TS0P live in the companion repo AbyanDimas/HP14SSMC (v1.1.3).
