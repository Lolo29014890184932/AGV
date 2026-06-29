/**
 * Generic sensor UI handler for ToF and line-follower
 *   - refresh distance & line values
 *   - toggle individual enable states
 */

$(document).ready(function () {
    // ToF elements
    const distanceDiv = $("#tof-distance");
    const enableSwitch = $("#tof-enable-switch");
    const tofAddressDiv = $("#tof-address");
    const tofIntervalSlider = $("#tof-interval-slider");
    const tofIntervalDisplay = $("#tof-interval-display");

    // Line follower elements
    const lfValuesDiv = $("#lf-values");
    const lfEnableSwitch = $("#lf-enable-switch");
    const lfAddressDiv = $("#lf-address");
    const lfIntervalSlider = $("#lf-interval-slider");
    const lfIntervalDisplay = $("#lf-interval-display");

    // Interval state
    let tofInterval = 1000;
    let lfInterval = 1000;
    let tofIntervalId = null;
    let lfIntervalId = null;

    function fetchSensorInfo() {
        // Fetch ToF sensor info
        $.ajax({
            url: "/api/agv/tof/info",
            type: "GET",
            dataType: "json",
            success: function (resp) {
                if (resp.data) {
                    const addr = resp.data.i2c_address;
                    tofAddressDiv.text("Address: " + addr);
                }
            }
        });

        // Fetch Line Follower sensor info
        $.ajax({
            url: "/api/agv/linefollower/info",
            type: "GET",
            dataType: "json",
            success: function (resp) {
                if (resp.data) {
                    const addr = resp.data.i2c_address;
                    lfAddressDiv.text("Address: " + addr);
                }
            }
        });
    }

    function fetchDistance() {
        // only fetch if tof enabled checkbox is currently checked
        if (enableSwitch.prop("checked")) {
            $.ajax({
                url: "/api/agv/tof/distance",
                type: "GET",
                dataType: "json",
                success: function (resp) {
                    if (resp.data && resp.data.status === "ok") {
                        if (resp.data.enabled) {
                            distanceDiv.text(resp.data.distance_mm + " mm");
                        } else {
                            distanceDiv.text("disabled");
                        }
                    } else {
                        distanceDiv.text("error");
                    }
                },
                error: function () {
                    distanceDiv.text("err");
                }
            });
        }
    }

    function fetchLineFollower() {
        if (lfEnableSwitch.prop("checked")) {
            $.ajax({
                url: "/api/agv/linefollower/sensors",
                type: "GET",
                dataType: "json",
                success: function (resp) {
                    if (resp.data && resp.data.sensors) {
                        lfValuesDiv.text(resp.data.sensors.join(", "));
                    }
                }
            });
        }
    }

    function setEnabled(value) {
        $.ajax({
            url: "/api/agv/tof/enable",
            type: "POST",
            contentType: "application/json",
            data: JSON.stringify({ enable: value }),
            success: function (resp) {
                if (resp.data) {
                    enableSwitch.prop("checked", resp.data.enabled);
                }
            }
        });
    }

    function setLfEnabled(value) {
        $.ajax({
            url: "/api/agv/linefollower/enable",
            type: "POST",
            contentType: "application/json",
            data: JSON.stringify({ enable: value }),
            success: function (resp) {
                if (resp.data) {
                    lfEnableSwitch.prop("checked", resp.data.enabled);
                }
            }
        });
    }

    // bind enable switch events
    enableSwitch.change(function () {
        setEnabled(enableSwitch.prop("checked"));
    });

    lfEnableSwitch.change(function () {
        setLfEnabled(lfEnableSwitch.prop("checked"));
    });

    // interval slider events
    tofIntervalSlider.on("input", function () {
        tofInterval = parseInt($(this).val());
        tofIntervalDisplay.text(tofInterval + "ms");
        // restart interval with new value
        clearInterval(tofIntervalId);
        tofIntervalId = setInterval(fetchDistance, tofInterval);
    });

    lfIntervalSlider.on("input", function () {
        lfInterval = parseInt($(this).val());
        lfIntervalDisplay.text(lfInterval + "ms");
        // restart interval with new value
        clearInterval(lfIntervalId);
        lfIntervalId = setInterval(fetchLineFollower, lfInterval);
    });

    // initial load
    fetchSensorInfo();
    fetchDistance();
    fetchLineFollower();

    // periodic refresh with configurable intervals
    tofIntervalId = setInterval(fetchDistance, tofInterval);
    lfIntervalId = setInterval(fetchLineFollower, lfInterval);
});