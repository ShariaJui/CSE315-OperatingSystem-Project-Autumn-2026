import java.io.Serializable;

public class TelemetrySnapshot implements Serializable {
    private static final long serialVersionUID = 1L;

    private final String hostName;
    private final double cpuLoadPercent;
    private final long usedMemoryMB;
    private final long totalMemoryMB;
    private final long timestamp;

    public TelemetrySnapshot(String hostName, double cpuLoadPercent,
                             long usedMemoryMB, long totalMemoryMB, long timestamp) {
        this.hostName = hostName;
        this.cpuLoadPercent = cpuLoadPercent;
        this.usedMemoryMB = usedMemoryMB;
        this.totalMemoryMB = totalMemoryMB;
        this.timestamp = timestamp;
    }

    public String getHostName() { return hostName; }
    public double getCpuLoadPercent() { return cpuLoadPercent; }
    public long getUsedMemoryMB() { return usedMemoryMB; }
    public long getTotalMemoryMB() { return totalMemoryMB; }
    public long getTimestamp() { return timestamp; }
}