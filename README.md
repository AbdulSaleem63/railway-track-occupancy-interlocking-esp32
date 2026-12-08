# Railway Track Occupancy & Fail-Safe Signal Interlocking Simulator (ESP32-S3)

An embedded **Railway Signaling & Telecom (S&T)** prototype implemented on the **ESP32-S3 DevKitC-1**. This project models a multi-block railway corridor with turnout route interlocking using a deterministic **Moore Finite State Machine (FSM)**, fail-safe active-low track circuit inputs, onboard RGB signal aspect indication, and real-time **USB-UART Station Master mimic-panel telemetry**.

---

## Repository Structure

```text
├── firmware/
│   └── Track_Occupancy.ino      # ESP32-S3 Moore FSM interlocking firmware
├── media/
│   ├── case1_green.png          # Line clear hardware + UART log
│   ├── case2_red.png            # Block 1 occupied fail-safe test
│   ├── case3_yellow.png         # Block 2 occupied caution aspect test
│   └── case4_turnout_red.png    # Turnout route conflict lock test
└── README.md
```

---

## 1. Engineering Objectives & Fail-Safe Principle
* **Collision Prevention:** Enforces mutual exclusion across consecutive railway track sections (**Block 1** and **Block 2**) and diverging switches (**Turnout**).
* **Fail-Safe Design (`INPUT_PULLUP`):** Track circuits are wired as active-low closed loops (`GND` = Clear). If a train occupies a block **or** a field sensor wire breaks/disconnects, the internal pull-up resistor drives the pin `HIGH (1)`, locking **Signal S1** into its most restrictive state (**RED – Stop**).
* **Glitch-Free Moore FSM:** Signal aspect outputs depend strictly on the current interlocking state, preventing combinational output glitches.

---

## 2. Hardware & Pin Configuration (ESP32-S3 DevKitC-1)

| Signal / Module | ESP32-S3 Pin | Electrical State & Operational Meaning |
| :--- | :--- | :--- |
| **Block 1 Track Circuit (`B1`)** | `GPIO 4` | `GND (0)` = Block 1 Clear \| `Open/HIGH (1)` = Occupied / Fault |
| **Block 2 Track Circuit (`B2`)** | `GPIO 5` | `GND (0)` = Block 2 Clear \| `Open/HIGH (1)` = Occupied / Fault |
| **Turnout / Point Switch (`T`)** | `GPIO 6` | `GND (0)` = Main Line Set \| `Open/HIGH (1)` = Diverted / Locked |
| **Signal S1 Aspect Indicator** | `GPIO 48` (Onboard RGB) | Displays **RED** (Stop), **YELLOW** (Caution), or **GREEN** (Proceed) |
| **Mimic Panel Telemetry** | `USB-UART (115200 bps)` | Streams real-time block occupancy and signal state logs |

---

## 3. Interlocking Truth Table

| Turnout (`T`) | Block 1 (`B1`) | Block 2 (`B2`) | Signal S1 Aspect | Operational Meaning |
| :---: | :---: | :---: | :---: | :--- |
| `1` (Diverted) | `X` (Any) | `X` (Any) | **RED (Stop)** | Route diverted/locked; main-line stop |
| `0` (Main Line) | `1` (Occupied) | `X` (Any) | **RED (Stop)** | Block 1 occupied or sensor wire break |
| `0` (Main Line) | `0` (Clear) | `1` (Occupied) | **YELLOW (Caution)** | Proceed prepared to stop at next signal |
| `0` (Main Line) | `0` (Clear) | `0` (Clear) | **GREEN (Proceed)** | Two consecutive blocks clear; full speed |

---

## 4. Hardware & Serial Monitor Verification

### Case 1: All Blocks Clear — GREEN [PROCEED]
![Case 1 Green](media/green.png)

### Case 2: Block 1 Occupied (Fail-Safe) — RED [STOP]
![Case 2 Red](media/red1.png)

### Case 3: Block 2 Occupied — YELLOW [CAUTION]
![Case 3 Yellow](media/yellow.png)

### Case 4: Turnout Diverted (Route Conflict) — RED [STOP]
![Case 4 Turnout Red](media/red.png)
