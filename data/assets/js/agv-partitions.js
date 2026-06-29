$(document).ready(function () {

  $("#load-esp32-partition-data").on("click", loadESP32PartitionData);

});


function loadESP32PartitionData() {

  $.ajax({
    url: "/api/info/esp32/partitions",
    method: "GET",
    contentType: "application/json",
    success: function (data) {
      // Populate the ESP32 partition table with the retrieved data (new API shape)
      var tableBody = $("#esp32-partition-table-body");
      tableBody.empty();

      if (!data || data.code !== 200 || !data.data || !Array.isArray(data.data.partitions)) {
        console.error("Unexpected response format", data);
        return;
      }

      $.each(data.data.partitions, function (_, item) {
        var $row = $("<tr>");
        $row.append($("<td>").text(item.name));
        $row.append($("<td>").text(item.type));
        $row.append($("<td>").text(item.subtype));
        $row.append($("<td>").text(item.address_begin));
        $row.append($("<td>").text(item.address_end));
        $row.append($("<td>").text(item.size_bytes + " (" + formatBytes(item.size_bytes) + ")"));
        $row.append($("<td>").text(item.size_hex_bytes));
        $row.append($("<td>").text(item.encrypted));
        tableBody.append($row);
      });
    },
    error: function (error) {
      console.error("Error loading ESP32 partition data:", error);
    }
  });
}

function formatBytes(bytes) {
  if (bytes === 0) return '0 Bytes';
  
  const k = 1024;
  const sizes = ['Bytes', 'KB', 'MB', 'GB'];
  const i = Math.floor(Math.log(bytes) / Math.log(k));
  
  return parseFloat((bytes / Math.pow(k, i)).toFixed(2)) + ' ' + sizes[i];
}