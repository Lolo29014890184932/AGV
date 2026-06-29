$(document).ready(function () {
  loadPageSettings();
  $("#save-pwm-enable").on("click", savePWMEnableCheckbox); // Handler nur referenzieren

  $("#channel-id").on("change", loadChannelSettings);
  $("#save-active-channels").on("click", saveActiveChannels);
  $("#save-channel-settings").on("click", saveChannelSettings);
  $("#reload-channel-settings").on("click", loadChannelSettings);
  $("#save-setNewPosition").on("click", saveNewPosition);
});

const showError = (msg) => document.getElementById('settings-error').textContent = msg || '';




async function saveNewPosition() {
    const channelId = parseInt($("#channel-id").val(), 10) - 1;
    const newPos = parseInt($("#new-pos").val(), 10);
    const minValue = parseInt($("#min-value").val(), 10);
    const maxValue = parseInt($("#max-value").val(), 10);

    // 1) Validierung
    const errors = [];
    // englisch für Konsistenz mit anderem Code
    if (Number.isNaN(newPos)) errors.push("New Position is not a valid number.");
    if (newPos < minValue || newPos > maxValue) errors.push(`New Position must be between ${minValue} and ${maxValue}.`);
    if (channelId < 0) errors.push("Invalid Channel ID.");

    if (errors.length) {
        showError(errors.join("\n"));
        return;
    }
    showError('');

    // 2) Payload definieren
    const payload = {
        channel: channelId,
        newPosition: newPos
    };

    // 3) POST-Helper
    const postJSON = async (url, body) => {
        const res = await fetch(url, {
            method: "POST",
            headers: {"Content-Type": "application/json"},
            body: JSON.stringify(body)
        });
        if (!res.ok) throw new Error(`HTTP ${res.status}`);
        const data = await res.json().catch(() => ({}));
        if (!(data && data.code === 200 && data.status === "success")) {
            throw new Error(`API-Fehler bei ${url}`);
        }
        return data;
    };

    // 4) API-Aufruf
    try {
        await postJSON("/api/agv/pwm/channel/setPosition", payload);
        console.log("Neue Position erfolgreich gesetzt.");
        loadChannelSettings(); // Serverzustand neu laden
    } catch (err) {
        console.error(err);
        showError(`Aktualisieren fehlgeschlagen: ${err.message}`);
    }
}

async function saveChannelSettings() {
  const btn = document.getElementById('save-channel-settings');

  // 1) Werte auslesen
  const channelId = parseInt($("#channel-id").val(), 10) - 1;
  const minValue = parseInt($("#min-value").val(), 10);
  const maxValue = parseInt($("#max-value").val(), 10);
  const startValue = parseInt($("#start-value").val(), 10);
  const fullSweepTime = parseInt($("#full-sweep-time").val(), 10);

  // 2) Validierung (gesammelt)
  const errors = [];

  const nums = {channelId, minValue, maxValue, startValue, fullSweepTime};
  for (const [k, v] of Object.entries(nums)) {
    if (Number.isNaN(v)) errors.push(`${k} ist keine gültige Zahl.`);
  }

  if (minValue < 0 || minValue > 180) errors.push("Min must be between 0 and 180.");
  if (maxValue < 0 || maxValue > 180) errors.push("Max must be between 0 and 180.");
  if (minValue >= maxValue) errors.push("Min must be less than Max.");
  if (startValue < minValue || startValue > maxValue) errors.push("Start must be between Min and Max.");
  if (fullSweepTime < 1 || fullSweepTime > 10000) errors.push("Full Sweep Time must be between 1 and 10000 ms.");
  if (channelId < 0) errors.push("Invalid Channel ID.");

  if (errors.length) {
    showError(errors.join("\n"));
    return;
  }
  showError('');

  // 3) Payload einmal definieren
  const payload = {
    channel: channelId,
    min: minValue,
    max: maxValue,
    startPos: startValue,
    fullSweepTime_ms: fullSweepTime
  };

  // 4) POST-Helper
  const postJSON = async (url, body) => {
    const res = await fetch(url, {
      method: "POST",
      headers: {"Content-Type": "application/json"},
      body: JSON.stringify(body)
    });
    if (!res.ok) throw new Error(`HTTP ${res.status}`);
    const data = await res.json().catch(() => ({}));
    if (!(data && data.code === 200 && data.status === "success")) {
      throw new Error(`API-Fehler bei ${url}`);
    }
    return data;
  };

  // 5) Sequenziell ausführen (Reihenfolge beibehalten)
  const endpoints = [
    "/api/agv/pwm/channel/setLimits",
    "/api/agv/pwm/channel/setFullSweepTime",
    "/api/agv/pwm/channel/setStartPosition"
  ];

  try {
    btn?.setAttribute('disabled', 'true');

    for (const url of endpoints) {
      await postJSON(url, payload);
    }

    console.log("Alle Einstellungen erfolgreich aktualisiert.");
    loadChannelSettings(); // Serverzustand neu laden
  } catch (err) {
    console.error(err);
    showError(`Aktualisieren fehlgeschlagen: ${err.message}`);
  } finally {
    btn?.removeAttribute('disabled');
  }
}


function saveActiveChannels() {
  var activeChannels = parseInt($("#active-channels").val());

  $.ajax({
    url: "/api/agv/pwm/setActiveServos",
    method: "POST",
    contentType: "application/json",
    data: JSON.stringify({ activeServos: activeChannels }),
    dataType: "json"
  }).done(function (res) {
    if (res && res.code === 200 && res.status === "success") {
      console.log("PWM settings updated successfully.");
      showError('');
      loadPageSettings(); // Serverzustand neu laden
    } else {
      console.error("Failed to update PWM settings.");
    }
  }).fail(function (err) {
    console.error("Request failed:", err);
  });
}






function savePWMEnableCheckbox() {
  var enabled = $("#pwm-enable").is(":checked");

  // optional: Button während Request sperren
  $("#save-pwm-enable").prop("disabled", true);

  $.ajax({
    url: "/api/agv/pwm/enable",
    method: "POST",
    contentType: "application/json",
    data: JSON.stringify({ enable: enabled }),
    dataType: "json"
  }).done(function (res) {
    if (res && res.code === 200 && res.status === "success") {
      console.log("PWM settings updated successfully.");
      showError('');
      loadPageSettings(); // Serverzustand neu laden
    } else {
      console.error("Failed to update PWM settings.");
    }
  }).fail(function (err) {
    console.error("Request failed:", err);
  }).always(function () {
    $("#save-pwm-enable").prop("disabled", false);
  });
}

function loadPageSettings() {
  $.ajax({
    url: "/api/agv/pwm/settings",
    method: "GET",
    dataType: "json"
  }).done(function(res) {
    if (res && res.code === 200 && res.status === "success" && res.data) {
      updatePageSettings(res.data);
    }
  }).fail(function(err) {
    console.error("Failed to fetch pwm page settings:", err);
  });
}

function updatePageSettings(data) {
  $("#pwm-enable").prop("checked", data.enabled);

  var disable = !data.enabled;
  $("#fieldset-settings").prop("disabled", disable);
  $("#fieldset-activeChannels").prop("disabled", disable);

  $("#active-channels").val(data.activeServos);

  $("#channel-id").attr("max", data.activeServos);

  $("#channel-id").val(1);

  loadChannelSettings();

}


function loadChannelSettings() {
  var channelId = parseInt($("#channel-id").val());

  $.ajax({
    url: "/api/agv/pwm/settings",
    method: "GET",
    dataType: "json"
  }).done(function(res) {
    if (res && res.code === 200 && res.status === "success" && res.data) {
      updateChannelSettings(res.data);
    }
  }).fail(function(err) {
    console.error("Failed to fetch channel settings:", err);
  });
}

function updateChannelSettings(data) {
  var channelId = parseInt($("#channel-id").val());

  var channelData = data.servos[channelId - 1];

  console.log("Updating channel settings for channel ID:", channelId, channelData);

  if (channelData) {
    $("#min-value").val(channelData.min);
    $("#max-value").val(channelData.max);
    $("#start-value").val(channelData.startPos);
    $("#full-sweep-time").val(channelData.fullSweepTime_ms);
    $("#current-pos").val(channelData.currentPos);
  } else {
    console.warn("Channel data not found for channel ID:", channelId);
  }
}