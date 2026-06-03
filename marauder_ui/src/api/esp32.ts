const BASE_URL = "http://192.168.4.1";

export const esp32Api = {
  async getInfo() {
    return fetch(`${BASE_URL}/api/info`).then(r => r.json());
  },

  async scanWifi() {
    return fetch(`${BASE_URL}/api/wifi/scan`).then(r => r.json());
  },

  async scanBLE() {
    return fetch(`${BASE_URL}/api/ble/scan`).then(r => r.json());
  },

  async getLogs() {
    return fetch(`${BASE_URL}/api/logs`).then(r => r.json());
  }
};