# Optional Problem B: Distributed Client-Server OS Resource Monitor (Java RMI) [Bonus]

## 1. Overview
This distributed Java RMI application decouples system telemetry collection (Client) from moving-window CPU/memory health analytics (Server) over TCP/IP sockets. It uses Serializable DTOs, thread-safe concurrent server storage, socket timeouts, heartbeat pings, and automatic crash/restart reconnection.

## 2. Folder & File Structure
- `src/TelemetryService.java` — Remote interface defining `analyzeTelemetry()` and `ping()`.
- `src/TelemetrySnapshot.java` & `src/AnalyticsReport.java` — `Serializable` DTOs (`serialVersionUID = 1L`).
- `src/TelemetryServiceImpl.java` — Server implementation (`UnicastRemoteObject`) using `ConcurrentHashMap` + `synchronized` for thread-safe multi-client history.
- `src/TelemetryServer.java` — Starts embedded RMI Registry on TCP port `1099` and binds `TelemetryService`.
- `src/TelemetryClient.java` — Fault-tolerant client with 3 s socket timeouts, heartbeat checks, RTT latency measurement, and auto-reconnect loop.
- `run_server.bat`, `run_client.bat`, `run_server.sh`, `run_client.sh` — Cross-platform startup scripts.
- `Optional_B_Report.pdf` — Distributed architecture justification report.

## 3. How the Code Works (Step-by-Step)
1. **Service Binding:** `TelemetryServer` starts an RMI registry on port `1099` and binds `TelemetryServiceImpl`.
2. **Telemetry & Serialization:** `TelemetryClient` gathers host CPU/memory telemetry, packs it into a `TelemetrySnapshot` DTO (passed by value via Java Object Serialization), and sends it over TCP/IP.
3. **Remote Analytics:** `TelemetryServiceImpl` maintains a 5-sample sliding window per host in a `ConcurrentHashMap`, computes average CPU and memory percentage, classifies health (`HEALTHY` / `WARNING` / `CRITICAL`), and returns an `AnalyticsReport` DTO.
4. **Fault Tolerance & Heartbeat:** Before each report, the client calls `service.ping()` expecting `"PONG"`. If the server stops or drops, the client catches the exception, sets `service = null`, and retries every 3 seconds without crashing—automatically reconnecting when the server restarts.

## 4. Core OS Theory & Viva Highlights
- **Why Pass-by-Value (Serialization)?** Client and server run in separate JVM address spaces; local memory pointers are invalid across nodes.
- **RMI vs. gRPC:** Java RMI uses JVM-only Object Serialization; gRPC uses compact language-neutral Protocol Buffers.
- **`transient` & `serialVersionUID`:** `transient` fields are skipped (arrive as `0`/`null`); mismatched `serialVersionUID` throws `InvalidClassException`.
- **Latency Benchmarking:** Client measures total Round-Trip Time (`RTT`) via `System.nanoTime()` and subtracts `serverProcessedTimeMs` to isolate network overhead.

## 5. How to Run (2 Separate Terminals)
**Windows (VS Code PowerShell — open 2 terminals using `+`):**
- Terminal 1 (Server):
```powershell
cd Optional_Problem_B_Distributed_Monitor
.\run_server.bat
```
- Terminal 2 (Client):
```powershell
cd Optional_Problem_B_Distributed_Monitor
.\run_client.bat
```
*(Press `Ctrl + C` in Terminal 1 to demonstrate fault tolerance — Terminal 2 retries without crashing and reconnects when you restart Terminal 1!)*