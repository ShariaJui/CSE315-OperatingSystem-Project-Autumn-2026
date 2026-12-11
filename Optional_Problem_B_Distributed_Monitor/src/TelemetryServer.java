import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;

public class TelemetryServer {
    public static void main(String[] args) {
        try {
            int port = 1099;
            TelemetryServiceImpl service = new TelemetryServiceImpl();
            Registry registry = LocateRegistry.createRegistry(port);
            registry.rebind("TelemetryService", service);
            System.out.println("=== Distributed Telemetry RMI Server running on port " + port + " ===");
        } catch (Exception e) {
            System.err.println("Server failed: " + e.getMessage());
            e.printStackTrace();
        }
    }
}