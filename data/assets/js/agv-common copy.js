$(document).ready(function () {




    $("#agv-identify").click(function (event) {

        $.ajax({
            url: 'api/agv/common/identify',
            type: "POST",
            data: {}, // Formulardaten statt JSON
            contentType: "application/x-www-form-urlencoded", // Formulardaten-Typ
            dataType: "json",
            success: function () {
                // Erfolgs-Callback
            }
        });
    })

    $("#agv-restart").click(function (event) {

        // Bestätigungsdialog anzeigen
        if (confirm("Möchten Sie das System wirklich neu starten?")) {
            $.ajax({
                url: 'api/agv/common/restart',
                type: "POST",
                data: {}, // Formulardaten statt JSON
                contentType: "application/x-www-form-urlencoded", // Formulardaten-Typ
                dataType: "json",
                success: function () {
                    // Erfolgs-Callbac
                },
                error: function () {
                    // Fehler-Callback
                   
                }
            });
        } else {
            // Abgebrochen
            console.log("Der Neustart wurde abgebrochen.");
        }
    })

});



