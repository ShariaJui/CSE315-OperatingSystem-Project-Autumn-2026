import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.util.concurrent.ConcurrentHashMap;
import java.util.ArrayDeque;
import java.util.Deque;

public class TelemetryServiceImpl extends UnicastRemoteObject implements TelemetryService {
    private static final int WINDOW_SIZE = 5;
    private final ConcurrentHashMap<String, Deque<Double>> cpuHistory = new ConcurrentHashMap<>();

    public TelemetryServiceImpl() throws RemoteException {
        super();
    }

    @Override
    public String ping() throws RemoteException {
        return "PONG";
    }

    @Override
    public AnalyticsReport analyzeTelemetry(TelemetrySnapshot snapshot) throws RemoteException {
        long start = System.currentTimeMillis();

        Deque<Double> history = cpuHistory.computeIfAbsent(snapshot.getHostName(), k -> new ArrayDeque<>());
        double avgCpu;
        synchronized (history) {
            if (history.size() >= WINDOW_SIZE) history.pollFirst();
            history.addLast(snapshot.getCpuLoadPercent());
            double sum = 0.0;
            for (double v : history) sum += v;
            avgCpu = sum / history.size();
        }

        double memPct = (snapshot.getTotalMemoryMB() > 0)
                ? (snapshot.getUsedMemoryMB() * 100.0 / snapshot.getTotalMemoryMB()) : 0.0;

        String status = "HEALTHY";
        if (avgCpu > 80.0 || memPct > 85.0) status = "CRITICAL";
        else if (avgCpu > 60.0 || memPct > 70.0) status = "WARNING";

        long elapsed = System.currentTimeMillis() - start;
        System.out.printf("[SERVER] Analyzed %s -> CPU=%.1f%%, Mem=%.1f%%, Status=%s%n",
                snapshot.getHostName(), snapshot.getCpuLoadPercent(), memPct, status);

        return new AnalyticsReport(avgCpu, memPct, status, elapsed);
    }
}
