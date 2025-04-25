<script>
/*    // Chart.js configuration and data
    import { ChartConfiguration } from 'chart.js';
import Chart from 'chart.js/auto';
    import {onMounted} from 'vue';

    const labels = [
      '1s',
      '2s',
      '3s',
      '4s',
      '5s',
      '6s',
      '7s',      
    ];


    const data = {
    labels: labels,
    datasets: [{
      label: 'My First dataset',
      backgroundColor: 'rgb(255, 99, 132)',
      borderColor: 'rgb(255, 99, 132)',
      data: [0, 10, 5, 2, 20, 30, 45],
    }]
  };

  const config = {
    type: 'line',
    data: data,
    options: {}
  }; */

 

    /*let chart; // Global chart instance
    const chartData = {
      temperature: {
        label: "Temperature (°C)",
        data: [22, 24, 23, 25, 26, 27, 26],
        borderColor: "red"
      },
      proximity: {
        label: "Proximity (m)",
        data: [1.5, 1.3, 1.8, 1.2, 1.6, 1.4, 1.7],
        borderColor: "blue"
      },
      light: {
        label: "Light Intensity (lux)",
        data: [300, 320, 310, 330, 340, 320, 310],
        borderColor: "orange"
      }
    };

    // Initialize the Chart.js chart
    function initializeChart(dataset) {
      const ctx = document.getElementById("sensorChart").getContext("2d");
      chart = new Chart(ctx, {
        type: "line",
        data: {
          labels: ["1s", "2s", "3s", "4s", "5s", "6s", "7s"],
          datasets: [
            {
              label: dataset.label,
              data: dataset.data,
              borderColor: dataset.borderColor,
              fill: false
            }
          ]
        }
      });
    }

    // Update the chart when the dropdown selection changes
    function updateChart() {
      const selectedPlot = document.getElementById("plotSelector").value;
      const dataset = chartData[selectedPlot];
      chart.data.datasets[0].label = dataset.label;
      chart.data.datasets[0].data = dataset.data;
      chart.data.datasets[0].borderColor = dataset.borderColor;
      chart.update();
    }

    // Initialize the chart with the default data (temperature)
    initializeChart(chartData.temperature);
*/

</script>

<template>
    <!-- Sensor Data & Trends -->
    <div class="row mb-4">
      <!-- Real-Time Sensor Values -->
      <div class="col-lg-6 mb-3">
        <div class="card shadow-sm">
          <div class="card-header bg-success text-white">Real-Time Sensor Values</div>
          <div class="card-body">
            <table class="table table-bordered mb-0">
              <thead class="table-light">
                <tr>
                  <th>Sensor</th>
                  <th>Value</th>
                </tr>
              </thead>
              <tbody id="real-time-sensor-table">
                <tr>
                  <td>Robot Speed</td>
                  <td id="robot_speed">1.2m</td>
                </tr>
                <tr>
                  <td>Average RPM</td>
                  <td id="average_rpm">25°C</td>
                </tr>
                <tr>
                  <td>Front Left Wheel</td>
                  <td id="front_left_wheel">1.2m</td>
                </tr>
                <tr>
                  <td>Front Right Wheel</td>
                  <td id="front_right_wheel">1.2m</td>
                </tr>
                <tr>
                  <td>Rear Left Wheel</td>
                  <td id="back_left_wheel">1.2m</td>
                </tr>
                <tr>
                  <td>Rear Right Wheel</td>
                  <td id="back_right_wheel">1.2m</td>
                </tr>
                <tr>
                  <td>Battery Voltage</td>
                  <td id="battery_voltage">1.2m</td>
                </tr>
                <tr>
                  <td>GPS Latitude</td>
                  <td id="gps_latitude">1.2m</td>
                </tr>
                <tr>
                  <td>GPS Longitude</td>
                  <td id="gps_longitude">1.2m</td>
                </tr>
                <tr>
                  <td>GPS Altitude</td>
                  <td id="gps_altitude">1.2m</td>
                </tr>
                <tr>
                  <td>Air Pressure</td>
                  <td id="pressure">1.2m</td>
                </tr>
                <tr>
                  <td>Temperature</td>
                  <td id="temperature">1.2m</td>
                </tr>
                <tr>
                  <td>Inductance</td>
                  <td id="inductance_value">300 lux</td>
                </tr>
              </tbody>
            </table>
          </div>
        </div>
      </div>
      <!-- Sensor Data Trends -->
      <<div class="col-lg-6 mb-3">
        <div class="card shadow-sm">
          <div class="card-header bg-warning text-white">Sensor Data Trends</div>
          <div class="card-body">
            <div class="mb-3">
              <label for="plotSelector" class="form-label">Select Sensor Plot:</label>
              <select id="plotSelector" class="form-select" onchange="updateChart()">
                <option value="temperature">Temperature</option>
                <option value="proximity">Proximity</option>
                <option value="light">Light Intensity</option>
              </select>
            </div>
            <apexcharts width="500" height="350" type="bar" :options="chartOptions" :series="series"></apexcharts>
          </div>
        </div>
      </div>
    </div>

    <!-- CSV-like Real-Time Sensor Data -->
    <div class="row mb-4">
      <div class="col">
        <div class="card shadow-sm">
          <div class="card-header bg-dark text-white">Real-Time Sensor Data (CSV Format)</div>
          <div class="card-body p-0">
            <table class="table table-bordered mb-0">
              <thead class="table-light">
                <tr>
                  <th>Timestamp</th>
                  <th>Temperature (°C)</th>
                  <th>Proximity (m)</th>
                  <th>Light Intensity (lux)</th>
                </tr>
              </thead>
              <tbody id="real-time-sensor-table-large">
                <!-- Data rows will be appended here dynamically -->
              </tbody>
            </table>
          </div>
        </div>
      </div>
    </div>


</template>

<style scoped>

</style>
