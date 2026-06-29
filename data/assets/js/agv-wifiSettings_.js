class WifiManager {

    // Statisches Klassenmitglied zur Verwaltung der Singleton-Instanz
    static instance = null;
        
    // Member-Variablen
    wifiSettings = {}; // Speichert WiFi-Einstellungen
    isInitialized = false; // Kontrolliert, ob die Klasse bereits initialisiert wurde
    joystickState = { // Speichert den Zustand des Joysticks
        prevX: -100,
        prevY: -100,
        newX: 0,
        newY: 0
    };
    joyInstance = null; // Speichert die Joystick-Instanz

    constructor() {
        if (WifiManager.instance) {
            return WifiManager.instance;
        }
        WifiManager.instance = this;

        this.joyInstance = new JoyStick('agv-joystick');
        this.joyInstance.setAutoReturnToCenter(true);

        this.init();
    }

    init() {
        if (!this.isInitialized) {
            document.addEventListener("DOMContentLoaded", () => {
                this.initWifiFields();
                this.initSaveModeFunctionality();
                this.initSaveAPModeData();
                this.initSaveWifi01ModeData();
                this.initSaveWifi02ModeData();
                this.initStepperEnableButtons();
                this.initPwmSliders();
                this.initJoystickInterval();
                this.isInitialized = true; // Sicherstellen, dass die Initialisierung nur einmal erfolgt
            });
        }
    }

    initStepperEnableButtons() {
        document.querySelectorAll("a[id^='stepper.enable-']").forEach(button => {
            button.addEventListener("click", (event) => {
                const elementId = event.target.id;
                console.log(elementId);

                const newEnableMode = elementId.split("-")[1];

                this.sendPostRequest('api/agv/stepper/enable', {
                    enable: newEnableMode
                });
            });
        });
    }

    initPwmSliders() {
        document.querySelectorAll("input[id^='slider.pwm-']").forEach(slider => {
            slider.addEventListener("change", (event) => {
                const elementId = event.target.id;
                console.log(elementId);

                const channel = elementId.split("-")[1];
                const newValue = event.target.value;

                console.log("Channel:", channel, "New Value:", newValue);

                this.sendPostRequest('api/agv/pwm/setPosition', {
                    pwmChannel: channel,
                    newPosition: newValue
                });
            });
        });
    }

    initJoystickInterval() {
        setInterval(() => {
            this.joystickState.newX = this.joyInstance.GetX();
            this.joystickState.newY = this.joyInstance.GetY();

            if (this.joystickState.prevX !== this.joystickState.newX || this.joystickState.prevY !== this.joystickState.newY) {
                console.log("Joystick X:", this.joystickState.newX, "Joystick Y:", this.joystickState.newY);

                this.joystickState.prevX = this.joystickState.newX;
                this.joystickState.prevY = this.joystickState.newY;

                const { velLeft, velRight } = this.velocityMixer(this.joystickState.newX, this.joystickState.newY);

                this.sendPostRequest('/api/agv/stepper/setVelocity', {
                    velLeftPerc: velLeft,
                    velRightPerc: velRight
                });

                console.log("Velocity Left:", velLeft, "Velocity Right:", velRight);
            }
        }, 100);
    }

    velocityMixer(newX, newY) {
        let velLeft = 0;
        let velRight = 0;

        const percentageOfInfluence = 0.50;

        if (newX >= 0) {
            velLeft = newY;
            velRight = newY * (1 - percentageOfInfluence * Math.abs(newX) / 100.0);
        } else {
            velLeft = newY * (1 - percentageOfInfluence * Math.abs(newX) / 100.0);
            velRight = newY;
        }

        return { velLeft, velRight };
    }

    async sendPostRequest(url, data) {
        try {
            const response = await fetch(url, {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/x-www-form-urlencoded'
                },
                body: new URLSearchParams(data).toString()
            });

            if (response.ok) {
                console.log(`${url} request succeeded`);
            } else {
                console.error(`${url} request failed:`, response.statusText);
            }
        } catch (error) {
            console.error(`Error during ${url} request:`, error);
        }
    }

    async initWifiFields() {
        try {
            const response = await fetch('/api/agv/wifi/getWifiSettings');
            const result = await response.json();

            if (response.ok && result.data) {
                const data = result.data;
                if (data.wifiMode) {
                    this.setActiveWifiMode(data.wifiMode);
                }

                if (data.ap.ssid && data.ap.passwd) {
                    document.getElementById("ap-ssid").value = data.ap.ssid;
                    document.getElementById("ap-password").value = data.ap.passwd;
                }

                if (data.wifi_01.ssid && data.wifi_01.passwd) {
                    document.getElementById("wifi-01-ssid").value = data.wifi_01.ssid;
                    document.getElementById("wifi-01-password").value = data.wifi_01.passwd;
                }

                if (data.wifi_02.ssid && data.wifi_02.passwd) {
                    document.getElementById("wifi-02-ssid").value = data.wifi_02.ssid;
                    document.getElementById("wifi-02-password").value = data.wifi_02.passwd;
                }
            } else {
                console.error('Error fetching WiFi settings:', result);
            }
        } catch (error) {
            console.error('Failed to fetch WiFi settings:', error);
        }
    }

    setActiveWifiMode(value) {
        document.querySelectorAll('input[name="wifi-mode"]').forEach((input) => {
            input.checked = input.value === value;
        });
    }

    validateWifiSSID(ssid, prefix) {
        const ssidRegex = prefix ? new RegExp(`^${prefix}[A-Za-z0-9_.!@#$%^&*()\\-]+$`) : /^[A-Za-z0-9_.!@#$%^&*()\\-]+$/;
        if (!ssidRegex.test(ssid)) {
            const errorMessage = `The SSID must ${prefix ? `start with '${prefix}' and ` : ''}contain only the following allowed characters: letters (A-Z, a-z), numbers (0-9), and special characters.`;
            this.createAlert("error", "Invalid SSID", errorMessage);
            return false;
        }
        return true;
    }

    validateWifiPassword(passwd) {
        const passwdRegex = /^[A-Za-z0-9!@#$%&*-,._]+$/;
        if (passwd.length < 8 || !passwdRegex.test(passwd)) {
            this.createAlert("error", "Invalid Password", "The password must be at least 8 characters long and contain only the allowed characters: letters, numbers, and certain special characters.");
            return false;
        }
        return true;
    }

    createAlert(type, titleText, contentText) {
        const cardBody = document.getElementById('agv-alertBox');
        cardBody.querySelectorAll('.alert').forEach(alert => alert.remove());

        const alertDiv = document.createElement('div');
        alertDiv.className = `alert ${type === 'success' ? 'alert-success' : 'alert-danger'}`;
        alertDiv.role = 'alert';

        const iconHTML = type === 'success' ? this.getSuccessIcon() : this.getErrorIcon();
        alertDiv.innerHTML = `
            <div class="d-flex">
                <div>${iconHTML}</div>
                <div>
                    <h4 class="alert-title">${titleText}</h4>
                    <div class="text-secondary">${contentText}</div>
                </div>
            </div>
        `;

        cardBody.appendChild(alertDiv);
    }

    getSuccessIcon() {
        return `
          <svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" fill="none"
            stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"
            class="icon alert-icon">
            <path stroke="none" d="M0 0h24v24H0z" fill="none"></path>
            <path d="M5 12l5 5l10 -10"></path>
          </svg>
        `;
    }

    getErrorIcon() {
        return `
          <svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" fill="none"
            stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"
            class="icon alert-icon">
            <path stroke="none" d="M0 0h24v24H0z" fill="none"></path>
            <path d="M3 12a9 9 0 1 0 18 0a9 9 0 0 0 -18 0"></path>
            <path d="M12 8v4"></path>
            <path d="M12 16h.01"></path>
          </svg>
        `;
    }
}

// Initialisiere die Klasse
new WifiManager();
