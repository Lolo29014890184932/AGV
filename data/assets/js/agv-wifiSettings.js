$(document).ready(function () {

    initWifiFields();

    init_SaveModeFunctionality();

    init_SaveAPModeData();
    init_Save_Wifi01_ModeData();
    init_Save_Wifi02_ModeData();

});



function init_Save_Wifi02_ModeData(){
    $("#wifi-02-save").click(() => {
        let ssid = $('#wifi-02-ssid').val();
        let passwd = $('#wifi-02-password').val();
        let prefix = '';

        // SSID und Passwort validieren
        if (!validateWifiSSID(ssid, prefix) || !validateWifiPassword(passwd)) {
            // Abbruch, falls die Validierung fehlschlägt
            return;
        }

        // Wenn die Validierung erfolgreich ist, führe den POST-Request aus
        $.ajax({
            url: '/api/agv/wifi/setModeData',
            type: "POST",
            data: JSON.stringify({
                mode: "wifi-02",
                ssid: ssid,
                passwd: passwd
            }),
            contentType: "application/json", // Formulardaten-Typ
            dataType: "json",
            success: function () {
                createAlert("success", "Wifi-02 Mode Saved", "The Wifi-02  mode data has been saved successfully. Please restart the device to apply changes.");
            },
            error: function () {
                createAlert("error", "Save Failed", "An error occurred while saving the Wifi-02 mode data. Please try again.");
            }
        });
    });
}




function init_Save_Wifi01_ModeData(){
    $("#wifi-01-save").click(() => {
        let ssid = $('#wifi-01-ssid').val();
        let passwd = $('#wifi-01-password').val();
        let prefix = '';

        // SSID und Passwort validieren
        if (!validateWifiSSID(ssid, prefix) || !validateWifiPassword(passwd)) {
            // Abbruch, falls die Validierung fehlschlägt
            return;
        }

        // Wenn die Validierung erfolgreich ist, führe den POST-Request aus
        $.ajax({
            url: '/api/agv/wifi/setModeData',
            type: "POST",
            data: JSON.stringify({
                mode: "wifi-01",
                ssid: ssid,
                passwd: passwd
            }),
            contentType: "application/json", // Formulardaten-Typ
            dataType: "json",
            success: function () {
                createAlert("success", "Wifi-01  Mode Saved", "The Wifi-01 mode data has been saved successfully. Please restart the device to apply changes.");
            },
            error: function () {
                createAlert("error", "Save Failed", "An error occurred while saving the Wifi-01 mode data. Please try again.");
            }
        });
    });
}


function init_SaveAPModeData(){
    $("#ap-save").click(() => {
        let ssid = $('#ap-ssid').val();
        let passwd = $('#ap-password').val();
        let prefix = 'agv_';

        // SSID und Passwort validieren
        if (!validateWifiSSID(ssid, prefix) || !validateWifiPassword(passwd)) {
            // Abbruch, falls die Validierung fehlschlägt
            return;
        }

        // Wenn die Validierung erfolgreich ist, führe den POST-Request aus
        $.ajax({
            url: '/api/agv/wifi/setModeData',
            type: "POST",
            data: JSON.stringify({
                mode: "ap",
                ssid: ssid,
                passwd: passwd
            }),
            contentType: "application/json", // Formulardaten-Typ
            dataType: "json",
            success: function () {
                createAlert("success", "AP Mode Saved", "The AP mode data has been saved successfully. Please restart the device to apply changes.");
            },
            error: function () {
                createAlert("error", "Save Failed", "An error occurred while saving the AP mode data. Please try again.");
            }
        });
    });
}

function validateWifiSSID(ssid, prefix) {
    // Überprüfen, ob die SSID mit dem angegebenen Präfix beginnt und nach dem Präfix nur erlaubte Zeichen enthält
    const ssidRegex = prefix ? new RegExp(`^${prefix}[A-Za-z0-9_.!@#$%^&*()\\-]+$`) : /^[A-Za-z0-9_.!@#$%^&*()\\-]+$/;
    if (!ssidRegex.test(ssid)) {
        let errorMessage = "The SSID must have additional characters and contain only the following allowed characters: letters (A-Z, a-z), numbers (0-9) and special characters.";
        if (prefix) {
            errorMessage = `The SSID must start with '${prefix}', ` + errorMessage;
        }
        createAlert("error", "Invalid SSID", errorMessage);
        return false;
    }
    return true;
}

function validateWifiPassword(passwd) {
    // Überprüfen, ob das Passwort mindestens 8 Zeichen lang ist und nur erlaubte Zeichen enthält
    const passwdRegex = /^[A-Za-z0-9!@#$%&*-,._]+$/;
    if (passwd.length < 8 || !passwdRegex.test(passwd)) {
        createAlert("error", "Invalid Password", "The password must be at least 8 characters long and contain only the following allowed characters: letters (A-Z, a-z), numbers (0-9), and the special characters !@#$%&*-,._");
        return false;
    }
    return true;
}

function init_SaveModeFunctionality() {
    $("#agv-wifi-saveMode").click(() => {
        var newMode = $('input[name="wifi-mode"]:checked').val();
        console.log('Aktiver Modus:', newMode);

        $.ajax({
            url: '/api/agv/wifi/setActiveMode',
            type: "POST",
            data: JSON.stringify({
                newMode: newMode
            }), // Formulardaten werden übergeben
            contentType: "application/json", // Formulardaten-Typ
            dataType: "json",
            success: function () {
                createAlert("success", "WiFi Mode Changed", "You need to restart the ESP32 to apply the changes.");
            },
            error: function () {
                createAlert("error", "Failed to Change WiFi Mode", "An error occurred while changing the WiFi mode. Please try again.");
            }
        });
    });
}



function initWifiFields() {

    // Abrufen der WiFi-Einstellungen und Setzen des aktiven Modus
    $.get('/api/agv/wifi/getWifiSettings', function (response) {

        if (response.code === 200 && response.data) {
            if (response.data.wifiMode) {
                var wifiMode = response.data.wifiMode;
                setActiveWifiMode(wifiMode);
            } else {
                console.error('No wifi mode set:', response);
            }

            if (response.data.ap.ssid && response.data.ap.passwd) {
                $("#ap-ssid").val(response.data.ap.ssid);
                $("#ap-password").val(response.data.ap.passwd);

            } else {
                console.error('Missing or wrong data for ap :', response);
            }


            if (response.data.wifi_01.ssid && response.data.wifi_01.passwd) {
                $("#wifi-01-ssid").val(response.data.wifi_01.ssid);
                $("#wifi-01-password").val(response.data.wifi_01.passwd);

            } else {
                console.error('Missing or wrong data for wifi 01 :', response);
            }

            if (response.data.wifi_02.ssid && response.data.wifi_02.passwd) {
                $("#wifi-02-ssid").val(response.data.wifi_02.ssid);
                $("#wifi-02-password").val(response.data.wifi_02.passwd);

            } else {
                console.error('Missing or wrong data for wifi 01 :', response);
            }

        } else {
            console.error('Fehler beim Abrufen der WiFi-Einstellungen oder ungültige Antwort:', response);
        }

    });

}

function setActiveWifiMode(value) {
    // Setze den Radio-Button mit dem entsprechenden Wert auf "checked"
    $('input[name="wifi-mode"]').each(function () {
        if ($(this).val() === value) {
            $(this).prop('checked', true);
        }
    });

}


// Hauptfunktion zur Erstellung des Alerts
function createAlert(type, titleText, contentText) {
    // Get the card-body element
    var $cardBody = $('#agv-alertBox');

    // Remove any existing alert within the card-body
    $cardBody.find('.alert').remove();

    // Wähle das richtige Icon basierend auf dem Typ
    var iconHTML = type === 'success' ? getSuccessIcon() : getErrorIcon();
    var alertClass = type === 'success' ? 'alert-success' : 'alert-danger';

    // Create the alert div using string concatenation
    var alertHTML =
        '<div class="alert ' + alertClass + '" role="alert">' +
        '<div class="d-flex">' +
        '<div>' + iconHTML + '</div>' +
        '<div>' +
        '<h4 class="alert-title">' + titleText + '</h4>' +
        '<div class="text-secondary">' + contentText + '</div>' +
        '</div>' +
        '</div>' +
        '</div>';

    // Append the new alert to the card body
    $cardBody.append(alertHTML);
}


// Funktionen für die SVG-Icons auslagern
function getSuccessIcon() {
    return `
      <svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" fill="none"
        stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"
        class="icon alert-icon">
        <path stroke="none" d="M0 0h24v24H0z" fill="none"></path>
        <path d="M5 12l5 5l10 -10"></path>
      </svg>
    `;
}

function getErrorIcon() {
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