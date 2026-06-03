import { useEffect, useState } from "react";
import { esp32Api } from "../api/esp32";

export default function DeviceInfo() {
  const [info, setInfo] = useState<any>(null);

  useEffect(() => {
    esp32Api.getInfo().then(setInfo);
  }, []);

  return (
    <div className="card">
      <h3>ESP32 Status</h3>

      {info && (
        <>
          <div>Chip: {info.chip}</div>
          <div>Flash: {info.flash}</div>
          <div>Heap: {info.heap}</div>
        </>
      )}
    </div>
  );
}