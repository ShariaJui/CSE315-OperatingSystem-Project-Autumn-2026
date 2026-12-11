import java.rmi.Remote;
import java.rmi.RemoteException;

public interface TelemetryService extends Remote {
    AnalyticsReport analyzeTelemetry(TelemetrySnapshot snapshot) throws RemoteException;
    String ping() throws RemoteException;
}
