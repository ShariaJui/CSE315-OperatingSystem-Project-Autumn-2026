import java.lang.management.ManagementFactory;
import java.net.InetAddress;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.util.Random;

public class TelemetryClient {
    private static final String HOST = "localhost";
    private static final int PORT = 1099;

    private static TelemetryService connect() throws Exception {
        Registry registry = LocateRegistry.getRegistry(HOST, PORT);
        return (TelemetryService) registry.lookup("TelemetryService");
    }

    public static void main(String[] args) throws Exception {
        System.setProperty("sun.rmi.transport.tcp.responseTimeout", "3000");
        System.setProperty("sun.rmi.transport.connectionTimeout", "3000");

        String hostName = InetAddress.getLocalHost().getHostName();
        TelemetryService service = null;
        Random rng = new Random();

        System.out.println("=== Distributed OS Resource Monitor Client Started ===");

        while (true) {
            try {
                if (service == null) {
                    System.out.println("[CLIENT] Connecting to RMI server...");
                    service = connect();
                    System.out.println("[CLIENT] Connected! Heartbeat: " + service.ping());
                }

                if (!"PONG".equals(service.ping())) {
                    throw new RuntimeException("Heartbeat failed");
                }

                Runtime rt = Runtime.getRuntime();
                long totalMB = rt.totalMemory() / (1024 * 1024);
                long usedMB = (rt.totalMemory() - rt.freeMemory()) / (1024 * 1024);
                double load = ManagementFactory.getOperatingSystemMXBean().getSystemLoadAverage();
                double cpuPct = (load >= 0) ? Math.min(100.0, load * 25.0) : (20.0 + rng.nextDouble() * 65.0);

                TelemetrySnapshot snap = new TelemetrySnapshot(
                        hostName, cpuPct, usedMB, totalMB, System.currentTimeMillis());

                long t0 = System.nanoTime();
                AnalyticsReport report = service.analyzeTelemetry(snap);
                double rttMs = (System.nanoTime() - t0) / 1e6;

                System.out.printf("[CLIENT] %s | RTT=%.2f ms%n", report, rttMs);

            } catch (Exception e) {
                System.err.println("[WARN] Connection lost (" + e.getMessage() + "). Retrying in 3s...");
                service = null;
            }
            Thread.sleep(3000);
        }
    }
}
