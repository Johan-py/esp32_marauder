import { esp32Api } from "../api/esp32";
import { useEsp32Store } from "../store/esp32Store";

export default function WifiScanner() {
  const wifi = useEsp32Store((s) => s.wifi);
  const setWifi = useEsp32Store((s) => s.setWifi);
  const addLog = useEsp32Store((s) => s.addLog);
  const addHistory = useEsp32Store((s) => s.addHistory);

  const scan = async () => {
    addLog("WiFi scan started");

    const res = await esp32Api.scanWifi();

    setWifi(res.networks);
    addHistory({ type: "wifi", data: res });

    addLog(`WiFi scan done: ${res.networks.length} networks`);
  };

  const rssiBar = (rssi: number) =>
    "█".repeat(Math.max(0, Math.min(10, Math.floor((rssi + 100) / 10))));

  return (
    <div className="card">
      <h3>WiFi Scanner</h3>

      <button onClick={scan}>Scan</button>

      {wifi.map((n, i) => (
        <div key={i}>
          <b>{n.ssid || "Hidden"}</b>
          <div>RSSI: {n.rssi} {rssiBar(n.rssi)}</div>
          <small>CH: {n.channel}</small>
        </div>
      ))}
    </div>
  );
}