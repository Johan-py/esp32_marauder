import { useEsp32Store } from "../store/esp32Store";

export default function HistoryPanel() {
  const history = useEsp32Store((s) => s.history);

  const exportJson = () => {
    const blob = new Blob(
      [JSON.stringify(history, null, 2)],
      { type: "application/json" }
    );

    const url = URL.createObjectURL(blob);

    const a = document.createElement("a");
    a.href = url;
    a.download = "recon-history.json";
    a.click();
  };

  return (
    <div className="card">
      <h3>History</h3>

      <button onClick={exportJson}>Export JSON</button>

      <div>Total scans: {history.length}</div>
    </div>
  );
}