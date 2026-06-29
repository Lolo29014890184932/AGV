class AgvController {
    constructor() {
        this.joystick = {
            prevX: -100,
            prevY: -100
        };
        this.joyInstance = new JoyStick('agv-joystick');
        this.joyInstance.setAutoReturnToCenter(true);

        this.init();
    }

    init() {
        document.addEventListener("DOMContentLoaded", () => {
            this.initStepperEnableButtons();
            this.initPwmSliders();
            this.initJoystickInterval();
        });
    }

    initStepperEnableButtons() {
        document.querySelectorAll("a[id^='stepper.enable-']").forEach(button => {
            button.addEventListener("click", (event) => {
                const elementId = event.target.id;
                console.log(elementId);

                const newEnableMode = elementId.split("-")[1];

                this.sendPostRequestJSON('api/agv/stepper/enable', {
                    stepper: newEnableMode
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

                this.sendPostRequestJSON('api/agv/pwm/setPosition', {
                    pwmChannel: channel,
                    newPosition: newValue
                });
            });
        });
    }

    initJoystickInterval() {
        setInterval(() => {
            this.joystick.newX = this.joyInstance.GetX();
            this.joystick.newY = this.joyInstance.GetY();

            if (this.joystick.prevX !== this.joystick.newX || this.joystick.prevY !== this.joystick.newY) {
                console.log("Joystick X:", this.joystick.newX, "Joystick Y:", this.joystick.newY);

                this.joystick.prevX = this.joystick.newX;
                this.joystick.prevY = this.joystick.newY;

                const { velLeft, velRight } = this.velocityMixer(this.joystick.newX, this.joystick.newY);

                this.sendPostRequestJSON('/api/agv/stepper/setVelocity', {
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

    async sendPostRequestJSON(url, data) {
        try {
            const response = await fetch(url, {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json'
                },
                body: JSON.stringify(data)
            });

            if (response.ok) {
                console.log(`${url} request succeeded`);
            } else {
                console.error(`${url} request failed:`, response.status, response.statusText);
                const text = await response.text();
                console.error('Response body:', text);
            }
        } catch (error) {
            console.error(`Error during ${url} request:`, error);
        }
    }
}

// Initialisiere die Klasse
new AgvController();
