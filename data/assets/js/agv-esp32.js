/**
 * ESP32 System Information UI Handler
 * Fetches and displays system information from multiple API endpoints
 */

$(document).ready(function () {
    // Variable to track uptime for smooth local updates between API fetches
    let lastFetchedUptimeSeconds = 0;
    let lastFetchTime = Date.now();

    // Load all ESP32 system information
    loadESP32SystemInfo();

    // Auto-refresh system info every 10 seconds
    setInterval(loadESP32SystemInfo, 10000);

    // Update uptime display every second with interpolated value
    setInterval(function () {
        const timeSinceLastFetch = (Date.now() - lastFetchTime) / 1000;
        const interpolatedUptime = lastFetchedUptimeSeconds + timeSinceLastFetch;
        $("#esp32-uptime-value").text(formatUptime(interpolatedUptime));
    }, 1000);

    // Manual reload button
    $("#agv-reload").click(function () {
        loadESP32SystemInfo();
    });

    /**
     * Load all ESP32 system data from API endpoints
     */
    function loadESP32SystemInfo() {
        // Fetch all data in parallel
        Promise.all([
            fetchAGVInfo(),
            fetchChipInfo(),
            fetchNetworkInfo(),
            fetchPartitionInfo()
        ]).catch(error => {
            console.error("Error loading ESP32 system info:", error);
        });
    }

    /**
     * Fetch AGV info including uptime
     */
    function fetchAGVInfo() {
        return $.ajax({
            url: "/api/info/agv",
            type: "GET",
            dataType: "json",
            success: function (response) {
                if (response.data && typeof response.data.uptime_sec === "number") {
                    lastFetchedUptimeSeconds = response.data.uptime_sec;
                    lastFetchTime = Date.now();
                    const formattedUptime = formatUptime(lastFetchedUptimeSeconds);
                    $("#esp32-uptime-value").text(formattedUptime);
                }
            },
            error: function (xhr, status, error) {
                console.error("Error fetching AGV info:", error);
            }
        });
    }

    /**
     * Fetch chip information including memory, CPU, flash
     */
    function fetchChipInfo() {
        return $.ajax({
            url: "/api/info/esp32/chip",
            type: "GET",
            dataType: "json",
            success: function (response) {
                if (response.data) {
                    populateChipInfo(response.data);
                    populateMemoryInfo(response.data.memory);
                    populateFlashInfo(response.data.flash);
                    populateChipFeatures(response.data);
                }
            },
            error: function (xhr, status, error) {
                console.error("Error fetching chip info:", error);
            }
        });
    }

    /**
     * Fetch network information (MAC addresses, IP config)
     */
    function fetchNetworkInfo() {
        return $.ajax({
            url: "/api/info/esp32/network",
            type: "GET",
            dataType: "json",
            success: function (response) {
                if (response.data) {
                    populateNetworkInfo(response.data);
                }
            },
            error: function (xhr, status, error) {
                console.error("Error fetching network info:", error);
            }
        });
    }

    /**
     * Fetch partition information
     */
    function fetchPartitionInfo() {
        return $.ajax({
            url: "/api/info/esp32/partitions",
            type: "GET",
            dataType: "json",
            success: function (response) {
                if (response.data && response.data.partitions) {
                    populatePartitionSummary(response.data.partitions);
                }
            },
            error: function (xhr, status, error) {
                console.error("Error fetching partition info:", error);
            }
        });
    }

    /**
     * Populate chip information (model, revision, SDK)
     */
    function populateChipInfo(data) {
        let content = '<dl class="row">';

        if (data.chip) {
            const chip = data.chip;
            content += createDefinitionItem("Model", chip.model || "--");
            content += createDefinitionItem("Revision", chip.revision || "--");
            content += createDefinitionItem("SDK Version", chip.sdk_version || "--");
            content += createDefinitionItem("Chip ID", chip.chip_id || "--");
        }

        if (data.cpu) {
            const cpu = data.cpu;
            content += createDefinitionItem("Reset Reason", data.reset?.reason_desc || "--");
        }

        content += '</dl>';
        $("#esp32-chip-info-content").html(content);

        // Update top panel values
        if (data.cpu) {
            $("#esp32-cpu-freq-value").text(data.cpu.frequency_mhz + " MHz");
            $("#esp32-cores-value").text(data.cpu.core_count);
        }
        if (data.reset) {
            $("#esp32-reset-reason-value").text(data.reset.reason_desc || "Unknown");
        }
    }

    /**
     * Populate memory information with progress bars
     */
    function populateMemoryInfo(memoryData) {
        if (!memoryData) return;

        let content = '<div class="space-y-3">';

        // Free Heap
        const freeHeap = memoryData.free_heap_bytes || 0;
        const totalHeap = memoryData.total_heap || 1;
        const heapPercent = Math.round((freeHeap / totalHeap) * 100);

        content += `
            <div>
                <div class="d-flex justify-content-between mb-2">
                    <span class="text-muted">Free Heap</span>
                    <span class="fw-bold">${formatBytes(freeHeap)} / ${formatBytes(totalHeap)}</span>
                </div>
                <div class="progress" role="progressbar">
                    <div class="progress-bar bg-success" style="width: ${heapPercent}%"></div>
                </div>
            </div>
        `;

        content += `
            <div class="row">
        `;

        // Min Free Heap
        const minFreeHeap = memoryData.min_free_heap_bytes || 0;
        content += createDefinitionItem("Min Free Heap", formatBytes(minFreeHeap));

        // Max Allocatable Heap
        if (memoryData.max_alloc_heap_bytes) {
            content += createDefinitionItem("Max Allocatable", formatBytes(memoryData.max_alloc_heap_bytes));
        }

        content += '</div></div>';
        $("#esp32-memory-info-content").html(content);
    }

    /**
     * Populate flash information
     */
    function populateFlashInfo(flashData) {
        if (!flashData) return;

        let content = '<dl class="row">';

        content += createDefinitionItem("Chip Size", formatBytes(flashData.chip_size_bytes || 0));
        content += createDefinitionItem("Mode", formatFlashMode(flashData.chip_mode || 0));
        content += createDefinitionItem("Speed", formatFlashSpeed(flashData.chip_speed_hz || 0));

        content += '</dl>';
        $("#esp32-flash-info-content").html(content);
    }

    /**
     * Populate network information
     */
    function populateNetworkInfo(networkData) {
        let content = '<dl class="row">';

        if (networkData.wifi_mac) {
            content += createDefinitionItem("WiFi MAC", networkData.wifi_mac);
        }
        if (networkData.bt_mac) {
            content += createDefinitionItem("BT MAC", networkData.bt_mac);
        }
        if (networkData.hostname) {
            content += createDefinitionItem("Hostname", networkData.hostname);
        }
        if (networkData.ip_address) {
            content += createDefinitionItem("IP Address", networkData.ip_address);
        }
        if (networkData.subnet_mask) {
            content += createDefinitionItem("Subnet Mask", networkData.subnet_mask);
        }

        if (content === '<dl class="row">') {
            content += '<p class="text-muted">No network information available</p>';
        }

        content += '</dl>';
        $("#esp32-network-info-content").html(content);
    }

    /**
     * Populate chip features
     */
    function populateChipFeatures(data) {
        let features = [];

        const featureMap = [
            { flag: 0x20, name: "2.4GHz WiFi" },
            { flag: 0x80, name: "Bluetooth LE" },
            { flag: 0x40, name: "Bluetooth Classic" },
            { flag: 0x01, name: "Embedded Flash" },
            { flag: 0x04, name: "IEEE 802.15.4" },
            { flag: 0x10, name: "Embedded PSRAM" }
        ];

        let content = '<div class="d-flex flex-wrap gap-2">';
        featureMap.forEach(feature => {
            // Note: Actual feature flags would need to be parsed from API response
            // This is a placeholder structure
            content += `<span class="badge badge-pill bg-blue-lt">✓ ${feature.name}</span>`;
        });
        content += '</div>';

        $("#esp32-features-content").html(content);
    }

    /**
     * Populate partition summary
     */
    function populatePartitionSummary(partitions) {
        let content = '<div class="space-y-2">';

        const mainTypes = ['nvs', 'otadata', 'app0', 'app1', 'spiffs', 'littlefs'];
        let foundCount = 0;

        mainTypes.forEach(type => {
            const partition = partitions.find(p => p.name && p.name.toLowerCase().includes(type));
            if (partition) {
                foundCount++;
                const sizeKB = partition.size_bytes / 1024;
                content += `<div class="d-flex justify-content-between"><span>${partition.name}</span><span class="fw-bold">${formatBytes(partition.size_bytes)}</span></div>`;
            }
        });

        if (foundCount === 0) {
            content += '<p class="text-muted">Partition information not available</p>';
        }

        content += '</div>';
        $("#esp32-partitions-summary-content").html(content);
    }

    /**
     * Helper: Create definition list item
     */
    function createDefinitionItem(label, value) {
        return `
            <dt class="col-sm-6">${label}</dt>
            <dd class="col-sm-6 text-end text-muted fw-bold">${value}</dd>
        `;
    }

    /**
     * Helper: Format bytes to human readable
     */
    function formatBytes(bytes) {
        if (bytes === 0) return "0 B";
        const k = 1024;
        const sizes = ["B", "KB", "MB", "GB"];
        const i = Math.floor(Math.log(bytes) / Math.log(k));
        return Math.round((bytes / Math.pow(k, i)) * 100) / 100 + " " + sizes[i];
    }

    /**
     * Helper: Format flash mode enum
     */
    function formatFlashMode(mode) {
        const modes = {
            0: "QIO",
            1: "QOUT",
            2: "DIO",
            3: "DOUT"
        };
        return modes[mode] || "Unknown (" + mode + ")";
    }

    /**
     * Helper: Format flash speed
     */
    function formatFlashSpeed(speedHz) {
        const speedMHz = speedHz / 1000000;
        return speedMHz + " MHz";
    }

    /**
     * Helper: Format uptime from seconds with smooth decimal handling
     */
    function formatUptime(seconds) {
        const totalSeconds = Math.floor(seconds);
        const hours = Math.floor(totalSeconds / 3600);
        const minutes = Math.floor((totalSeconds % 3600) / 60);
        const secs = totalSeconds % 60;

        return String(hours).padStart(2, "0") + ":" +
               String(minutes).padStart(2, "0") + ":" +
               String(secs).padStart(2, "0");
    }
});
