
$(document).ready(function () {


    var joy = new JoyStick('agv-joystick'
        // ,{
        // title: "AGV Joystick",
        // width: 150, // Beispielgröße; passe sie nach Bedarf an
        // height: 150,
        // internalFillColor: "#4361ee", // Tabler.io Primärfarbe (dunkleres Blau)
        // internalLineWidth: 2,
        // internalStrokeColor: "#4361ee", // Dunkelblau für Umrandung
        // externalLineWidth: 2,
        // externalStrokeColor: "#4361ee"}
    );

    joy.setAutoReturnToCenter(true);


    joystick = {};
    joystick.prevX = -100;
    joystick.prevY = -100;



    $("a[id^='stepper.enable-']").click(function (event) {

        let elementId = this.id; // ID des angeklickten Elements auslesen
        console.log(elementId); // ID in der Konsole ausgeben

        newEnableMode = elementId.split("-")[1];

        $.ajax({
            url: 'api/agv/stepper/enable',
            type: "POST",
            data: JSON.stringify({
                stepper: newEnableMode
            }), // JSON-Daten
            contentType: 'application/json', // Formulardaten-Typ
            dataType: "json",
            success: function (response) {
                console.log("Stepper state updated:", response);
            },
            error: function (xhr, status, error) {
                console.error("Error:", status, error);
            }
        });
    })

    $("input[id^='slider.pwm-']").on("change", function (event) {

        let elementId = this.id; // ID des angeklickten Elements auslesen
        console.log(elementId); // ID in der Konsole ausgeben

        let channel = elementId.split("-")[1]; // Kanalnummer aus der ID extrahieren
        let newValue = this.value; // Den aktuellen Wert des Sliders auslesen

        console.log("Channel:", channel, "New Value:", newValue); // Ausgabe zur Überprüfung

        $.ajax({
            url: 'api/agv/pwm/channel/setPosition',
            type: "POST",
            data: JSON.stringify({
                channel: parseInt(channel, 10),
                newPosition: parseInt(newValue, 10)
            }),
            contentType: 'application/json', // Formulardaten-Typ
            dataType: "json",
            success: function () {
                // Erfolgs-Callback
            }
        });
    })




    setInterval(
        function () {
            joystick.newX = joy.GetX();
            joystick.newY = joy.GetY();

            if (joystick.prevX != joystick.newX || joystick.prevY != joystick.newY) {

                // Ausgabe der neuen Werte in der Konsole
                console.log("Joystick X:", joystick.newX, "Joystick Y:", joystick.newY);

                joystick.prevX = joystick.newX;
                joystick.prevY = joystick.newY;


                let { velLeft, velRight } = velocityMixer(joystick.newX, joystick.newY);

                // --- Sicherstellen, dass es echte Zahlen sind (Double) ---
                velLeft = parseFloat(velLeft);
                velRight = parseFloat(velRight);

                // Wenn einer der Werte ungültig ist -> abbrechen
                if (isNaN(velLeft) || isNaN(velRight)) {
                    console.error("Invalid velocity values:", velLeft, velRight);
                    return;
                }

                // Optional: auf bestimmte Grenzen clampen (z. B. -100 bis 100)
                velLeft = Math.max(-100.0, Math.min(100.0, velLeft));
                velRight = Math.max(-100.0, Math.min(100.0, velRight));


                $.ajax({
                    url: '/api/agv/stepper/setVelocity',
                    type: "POST",
                    data: JSON.stringify({
                        velLeft_perc: velLeft,
                        velRight_perc: velRight
                    }), // Formulardaten statt JSON
                    contentType: 'application/json', // Formulardaten-Typ
                    dataType: "json",
                    success: function () {
                        // Erfolgs-Callback
                    }
                });
                console.log("Velocity Left:", velLeft, "Velocity Right:", velRight);
            }
        }
        , 100);


    function velocityMixer(newX, newY) {
        let velLeft = 0;
        let velRight = 0;

        const percentageOfInfluence = 0.50;

        if (newX >= 0) { // Falls newX positiv oder null ist
            velLeft = newY;
            velRight = newY * (1 - percentageOfInfluence * Math.abs(newX) / 100.0);
        } else { // Falls newX negativ ist
            velLeft = newY * (1 - percentageOfInfluence * Math.abs(newX) / 100.0);
            velRight = newY;
        }

        return { velLeft, velRight };
    }

});