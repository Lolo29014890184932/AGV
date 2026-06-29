function loadScript(src, callback) {
    let script = document.createElement('script');
    script.src = src;
    script.onload = callback;
    document.head.appendChild(script);
}

function loadStylesheet(href, callback) {
    let link = document.createElement('link');
    link.rel = 'stylesheet';
    link.href = href;
    link.onload = callback;
    document.head.appendChild(link);
}

// Funktion, die ausgeführt wird, nachdem alle Skripte geladen sind
function runAfterLoad() {
    $(document).ready(function () {
        $("#agv-identify").click(function (event) {
            $.ajax({
                url: 'api/agv/common/identify',
                type: "POST",
                data: JSON.stringify({ mode: "flash" }), // JSON-Daten senden
                contentType: "application/json", // JSON-Daten-Typ
                dataType: "json",
                success: function () {
                    console.log("Identifizieren erfolgreich.");
                },
                error: function (xhr, status, error) {
                    console.error("Fehler beim Identifizieren:", xhr.responseText);
                }
            });
        });

        $("#agv-restart").click(function (event) {
            if (confirm("Möchten Sie das System wirklich neu starten?")) {
                $.ajax({
                    url: 'api/agv/common/restart',
                    type: "POST",
                    data: {}, // Formulardaten statt JSON
                    contentType: "application/x-www-form-urlencoded", // Formulardaten-Typ
                    dataType: "json",
                    success: function () {
                        console.log("Neustart erfolgreich.");
                    },
                    error: function () {
                        console.error("Fehler beim Neustart.");
                    }
                });
            } else {
                console.log("Der Neustart wurde abgebrochen.");
            }
        });
    });
}

// CSS laden und dann die Skripte nacheinander
loadStylesheet('./assets/css/tabler.min.css', () => {
    console.log('CSS geladen');

    loadScript('./assets/js/jquery-3.7.1.min.js', () => {
        console.log('jQuery geladen');

        loadScript('./assets/js/tabler.min.js', () => {
            console.log('Tabler geladen');

            // Ausführen des gegebenen Funktionscodes
            runAfterLoad();
        });
    });
});
