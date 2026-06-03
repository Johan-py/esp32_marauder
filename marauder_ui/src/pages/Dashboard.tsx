import WifiScanner from "../components/WifiScanner";
import BleScanner from "../components/BleScanner";
import DeviceInfo from "../components/DeviceInfo";
import LogsPanel from "../components/LogsPanel";
import HistoryPanel from "../components/HistoryPanel";

export default function Dashboard() {
  return (
    <div style={{ padding: 20 }}>
      <h1>IoT RECON DASHBOARD</h1>

      <DeviceInfo />

      <div style={{ display: "grid", gridTemplateColumns: "1fr 1fr", gap: 10 }}>
        <WifiScanner />
        <BleScanner />
      </div>

      <LogsPanel />
      <HistoryPanel />
    </div>
  );
}