import java.io.Serializable;

public class AnalyticsReport implements Serializable {
    private static final long serialVersionUID = 1L;

    private final double avgCpu;
    private final double memUsagePercent;
    private final String healthStatus;
    private final long serverProcessedTimeMs;

    public AnalyticsReport(double avgCpu, double memUsagePercent,
                           String healthStatus, long serverProcessedTimeMs) {
        this.avgCpu = avgCpu;
        this.memUsagePercent = memUsagePercent;
        this.healthStatus = healthStatus;
        this.serverProcessedTimeMs = serverProcessedTimeMs;
    }

    @Override
    public String toString() {
        return String.format("AvgCPU=%.2f%% | MemUsage=%.2f%% | Status=%s | ServerProcTime=%dms",
                avgCpu, memUsagePercent, healthStatus, serverProcessedTimeMs);
    }
}
