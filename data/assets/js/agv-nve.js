$(document).ready(function () {
 
  $("#load-nve-data").on("click", loadNVESettings);

});


function loadNVESettings() {

  var namespace = "agv";
  $.ajax({
    url: "/api/nve/listKeysAndValues",
    method: "POST",
    data: JSON.stringify({ namespace: namespace }),
    contentType: "application/json",
    success: function (data) {
      // Populate the NVE settings table with the retrieved data (new API shape)
      var tableBody = $("#nve-table-body");
      tableBody.empty();

      if (!data || data.code !== 200 || !data.data || !Array.isArray(data.data.items)) {
        console.error("Unexpected response format", data);
        return;
      }

      $.each(data.data.items, function (_, item) {
        var $row = $("<tr>");
        $row.append($("<td>").text(item.key));
        $row.append($("<td>").text(item.typeId));
        $row.append($("<td>").text(item.typeName));
        $row.append($("<td>").text(item.value));
        tableBody.append($row);
      });
    },
    error: function (error) {
      console.error("Error loading NVE settings:", error);
    }
  });
}
