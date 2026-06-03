import { create } from "zustand";

export type Wifi = {
  ssid: string;
  rssi: number;
  channel: number;
  encryption: number;
};

export type Ble = {
  name: string;
  address: string;
  rssi: number;
  uuid?: string;
};

type State = {
  wifi: Wifi[];
  ble: Ble[];
  logs: string[];
  history: any[];

  setWifi: (w: Wifi[]) => void;
  setBle: (b: Ble[]) => void;
  addLog: (l: string) => void;
  addHistory: (h: any) => void;
};

export const useEsp32Store = create<State>((set) => ({
  wifi: [],
  ble: [],
  logs: [],
  history: [],

  setWifi: (wifi) => set({ wifi }),
  setBle: (ble) => set({ ble }),

  addLog: (log) =>
    set((s) => ({ logs: [...s.logs, log] })),

  addHistory: (h) =>
    set((s) => ({ history: [...s.history, h] })),
}));