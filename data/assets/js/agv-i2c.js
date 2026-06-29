/**
 * I2C Scanner UI Handler
 * Manages the I2C device scanner button, loading spinner, and results display
 */

$(document).ready(function () {
    // Cache DOM elements for performance
    const scanBtn = $("#agv-i2c-scan-btn");
    const spinner = $("#agv-i2c-spinner");
    const statusDiv = $("#agv-i2c-status");
    const statusText = $("#agv-i2c-status-text");
    const resultsDiv = $("#agv-i2c-results");
    const resultsTbody = $("#agv-i2c-devices-tbody");
    const noDevicesDiv = $("#agv-i2c-no-devices");

    /**
     * Handle scan button click
     */
    scanBtn.click(function (event) {
        event.preventDefault();

        // Disable button and show spinner
        scanBtn.prop("disabled", true);
        spinner.removeClass("d-none");
        statusText.text("Scanning I2C bus...");
        statusDiv.removeClass("d-none").removeClass("alert-warning").addClass("alert-info");

        // Hide previous results
        resultsDiv.addClass("d-none");
        noDevicesDiv.addClass("d-none");
        resultsTbody.empty();

        // Perform AJAX request to scan
        $.ajax({
            url: "/api/agv/i2c/scan",
            type: "GET",
            dataType: "json",
            success: function (response) {
                handleScanSuccess(response);
            },
            error: function (xhr, status, error) {
                console.error("I2C scan error:", xhr.responseText);
                handleScanError(xhr);
            },
            complete: function () {
                // Re-enable button and hide spinner
                scanBtn.prop("disabled", false);
                spinner.addClass("d-none");
            }
        });
    });

    /**
     * Handle successful scan response
     */
    function handleScanSuccess(response) {
        console.log("I2C scan response:", response);

        // Check if response contains data
        if (!response.data) {
            handleScanError(null);
            return;
        }

        const devices = response.data.devices || [];
        const devicesFound = response.data.devicesFound || 0;

        if (devicesFound === 0) {
            statusText.text("Scan complete: No devices found");
            statusDiv.removeClass("alert-info").addClass("alert-warning");
            noDevicesDiv.removeClass("d-none");
        } else {
            statusText.text(`Scan complete: ${devicesFound} device(s) found`);
            statusDiv.removeClass("alert-warning").addClass("alert-info");
            populateDevicesTable(devices);
            resultsDiv.removeClass("d-none");
        }
    }

    /**
     * Handle scan error
     */
    function handleScanError(xhr) {
        statusText.text("Error during I2C scan. Please try again.");
        statusDiv.removeClass("alert-info").addClass("alert-warning");
        resultsTbody.empty();
        resultsDiv.addClass("d-none");
        noDevicesDiv.addClass("d-none");
    }

    /**
     * Populate the results table with device information
     */
    function populateDevicesTable(devices) {
        resultsTbody.empty();

        devices.forEach(function (device) {
            const row = $("<tr>")
                .append($("<td>").text(device.name || "-"))
                .append($("<td>").text(device.address_dec || "-"))
                .append($("<td>").text(device.address_hex || "-"));

            resultsTbody.append(row);
        });
    }
});
