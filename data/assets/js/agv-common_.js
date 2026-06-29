class AgvController {
    constructor() {
        this.init();
    }

    init() {
        document.addEventListener("DOMContentLoaded", () => {
            this.setupEventListeners();
        });
    }

    setupEventListeners() {
        document.getElementById("agv-identify").addEventListener("click", () => this.identify());
        document.getElementById("agv-restart").addEventListener("click", () => this.restart());
    }

    async sendRequest(url, method = 'POST', body = '') {
        try {
            const response = await fetch(url, {
                method: method,
                headers: {
                    'Content-Type': 'application/x-www-form-urlencoded'
                },
                body: body
            });

            if (response.ok) {
                console.log(`${url} Anfrage war erfolgreich.`);
            } else {
                console.error(`Fehler bei der Anfrage an ${url}:`, response.statusText);
            }
        } catch (error) {
            console.error(`Ein Fehler ist bei der Anfrage an ${url} aufgetreten:`, error);
        }
    }

    async identify() {
        await this.sendRequest('api/agv/common/identify');
    }

    async restart() {
        if (confirm("Möchten Sie das System wirklich neu starten?")) {
            await this.sendRequest('api/agv/common/restart');
        } else {
            console.log("Der Neustart wurde abgebrochen.");
        }
    }
}

// Initialisiere die Klasse
new AgvController();
