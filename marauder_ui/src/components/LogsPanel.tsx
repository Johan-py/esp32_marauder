import { useEsp32Store } from "../store/esp32Store";

export default function LogsPanel() {
  const logs = useEsp32Store((s) => s.logs);

  return (
    <div className="card">
      <h3>Logs</h3>

      <pre style={{ maxHeight: 200, overflow: "auto" }}>
        {logs.join("\n")}
      </pre>
    </div>
  );
}