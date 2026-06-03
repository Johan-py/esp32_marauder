export interface DeviceInfo {
  chip: string;
  flash: number;
  heap: number;
}

export interface WifiNetwork {
  ssid: string;
  rssi: number;
  channel: number;
  encryption: number;
}

export interface WifiScanResponse {
  networks: WifiNetwork[];
}