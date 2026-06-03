import { esp32Api } from "../api/esp32";
import { useEsp32Store } from "../store/esp32Store";

export default function BleScanner() {
  const ble = useEsp32Store((s) => s.ble);
  const setBle = useEsp32Store((s) => s.setBle);
  const addLog = useEsp32Store((s) => s.addLog);
  const addHistory = useEsp32Store((s) => s.addHistory);

  const scan = async () => {
    addLog("BLE scan started");

    const res = await esp32Api.scanBLE();

    setBle(res.devices);
    addHistory({ type: "ble", data: res });

    addLog(`BLE scan done: ${res.devices.length} devices`);
  };

  return (
    <div className="card">
      <h3>BLE Devices</h3>

      <button onClick={scan}>Scan</button>

      {ble.map((d, i) => (
        <div key={i}>
          <b>{d.name || "Unknown"}</b>
          <div>{d.address}</div>
          <div>RSSI: {d.rssi}</div>
        </div>
      ))}
    </div>
  );
}