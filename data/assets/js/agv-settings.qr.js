class AGV_QRCodeProvider {
    static instance = null;

    constructor() {
        if (AGV_QRCodeProvider.instance) {
            return AGV_QRCodeProvider.instance;
        }
        AGV_QRCodeProvider.instance = this;

        this.init();
    }

    init() {
        document.addEventListener("DOMContentLoaded", () => {
            this.qrcodeItems = this.qrcodeItems || [];

            this.createWifiQRCode();
            this.createUrlQRCode();
        });
    }

    async setActive(compId, isActive) {
        // Suche nach dem Element mit der angegebenen ID
        const targetElement = document.getElementById(compId);
        if (!targetElement) {
            console.error(`Fehler: Das Element mit der ID "${compId}" oder ein erforderliches übergeordnetes Element wurde nicht gefunden.`);
            return;
        }

        // Suche das nächstgelegene übergeordnete Element mit der Klasse "card"
        let parentCard = targetElement.closest('.card');
        if (!parentCard) {
            console.error(`Fehler: Das Element mit der ID "${compId}" oder ein erforderliches übergeordnetes Element wurde nicht gefunden.`);
            return;
        }

        // Suche das Element mit der Klasse "ribbon" im übergeordneten "card"-Element
        let ribbonElement = parentCard.querySelector('.ribbon');
        if (!ribbonElement) {
            console.error(`Fehler: Das Element mit der ID "${compId}" oder ein erforderliches übergeordnetes Element wurde nicht gefunden.`);
            return;
        }

        // Setze oder entferne die Klasse "d-none" basierend auf dem isActive-Parameter
        if (isActive) {
            ribbonElement.classList.remove('d-none');
        } else {
            ribbonElement.classList.add('d-none');
        }
    }



    createWifiQRCodeText(ssid, password) {
        // Construct the Wi-Fi QR code text format
        const qrCodeText = `WIFI:T:WPA;S:${ssid};P:${password};;`;
        return qrCodeText;
    }

    async createWifiQRCode() {
        try {
            let wifiSettings = await this.send_GET_Request("/api/agv/wifi/getWifiSettings");

            if (wifiSettings && wifiSettings.data) {
                if (wifiSettings.data.ap && wifiSettings.data.ap.ssid && wifiSettings.data.ap.passwd) {
                    this.createWifiQRCodeObjects("agv-qrcode-wifi-ap", wifiSettings.data.ap.ssid, wifiSettings.data.ap.passwd);
                }

                if (wifiSettings.data["wifi_01"] && wifiSettings.data["wifi_01"].ssid && wifiSettings.data["wifi_01"].passwd) {
                    this.createWifiQRCodeObjects("agv-qrcode-wifi-01", wifiSettings.data["wifi_01"].ssid, wifiSettings.data["wifi_01"].passwd);
                }

                if (wifiSettings.data["wifi_02"] && wifiSettings.data["wifi_02"].ssid && wifiSettings.data["wifi_02"].passwd) {
                    this.createWifiQRCodeObjects("agv-qrcode-wifi-02", wifiSettings.data["wifi_02"].ssid, wifiSettings.data["wifi_02"].passwd);
                }

                if (wifiSettings.data.wifiMode == "ap") { 
                   this.setActive("agv-qrcode-wifi-ap", true);
                   this.setActive("agv-qrcode-wifi-01", false);
                   this.setActive("agv-qrcode-wifi-02", false);
                }
                else if (wifiSettings.data.wifiMode == "wifi-01") { 
                    this.setActive("agv-qrcode-wifi-ap", false);
                    this.setActive("agv-qrcode-wifi-01", true);
                    this.setActive("agv-qrcode-wifi-02", false);
                }
                else if (wifiSettings.data.wifiMode == "wifi-02") { 
                    this.setActive("agv-qrcode-wifi-ap", false);
                    this.setActive("agv-qrcode-wifi-01", false);
                    this.setActive("agv-qrcode-wifi-02", true);
                }
                console.log(wifiSettings);
                // Zusätzliche Logik zur Erstellung des QR-Codes könnte hier hinzugefügt werden
            }
        } catch (error) {
            console.error("Fehler beim Abrufen der WiFi-Einstellungen:", error);
        }
    }

    createWifiQRCodeObjects(compId, ssid, pw) {
        let qrCodeText = this.createWifiQRCodeText(ssid, pw);
        const qrcodeContainer = document.getElementById(compId);

        if (qrcodeContainer) {
            this.qrcodeItems.push(new QRCode(qrcodeContainer, {
                text: qrCodeText,
                width: 250,
                height: 250, // Gleiche Höhe wie Breite für ein Quadrat
                colorDark: '#000',
                colorLight: '#fff',
                correctLevel: QRCode.CorrectLevel.H
            }));
        } else {
            console.error(`Container mit der ID "${compId}" wurde nicht gefunden.`);
        }
    }

    async createUrlQRCode() {
        // Beispielnutzung
        let baseUrl = this.getBaseUrl();
        console.log(baseUrl);
        // Logik zur Erstellung des URL-QR-Codes könnte hier hinzugefügt werden

        const qrcodeContainer = document.getElementById('agv-qrcode-webpage');

        this.qrcodeItems.push(new QRCode(qrcodeContainer, {
            text: baseUrl,
            width: 250,
            height: 250, // Gleiche Höhe wie Breite für ein Quadrat
            colorDark: '#000',
            colorLight: '#fff',
            correctLevel: QRCode.CorrectLevel.H
        }));

    }

    getBaseUrl() {
        const { protocol, hostname, port } = window.location;
        return `${protocol}//${hostname}${port ? `:${port}` : ''}`;
    }

    async send_GET_Request(url) {
        try {
            const response = await fetch(url, {
                method: 'GET',
                headers: {
                    'Content-Type': 'application/json'
                }
            });

            if (response.ok) {
                console.log(`${url} Anfrage war erfolgreich.`);
                const jsonResponse = await response.json(); // Umwandeln der Antwort in ein JavaScript-Objekt
                return jsonResponse; // Rückgabe des JavaScript-Objekts
            } else {
                console.error(`Fehler bei der Anfrage an ${url}:`, response.statusText);
                return null; // Rückgabe von null bei Fehler
            }
        } catch (error) {
            console.error(`Ein Fehler ist bei der Anfrage an ${url} aufgetreten:`, error);
            return null; // Rückgabe von null bei Ausnahme
        }
    }
}

// Initialisiere die Klasse
new AGV_QRCodeProvider();
