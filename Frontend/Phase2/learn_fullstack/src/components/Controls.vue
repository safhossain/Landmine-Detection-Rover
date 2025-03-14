<script setup>

</script>

<template>
      <!-- Rover & Camera Controls -->
       <div class="container col-span-6 grid grid-cols-2 gap-6">
        <div class="row mb-4">
        <!-- Rover Controls Card -->
        <div class="col-span-6 grid grid-cols-2 gap-6">
          <div class="card-rover shadow-sm">
            <div class="card-rover-header bg-base-300 text-white">Rover Controls</div>
            <div class="card-rover-body text-center" id="buttonControls">
              <div class="control-buttons">
                <button class="btn btn-primary" onclick="sendCommand('forward')">⯅</button><br>
                <button class="btn btn-primary" onclick="sendCommand('left')">⯇</button>
                <button class="btn btn-error" onclick="sendCommand('stop')">■</button>
                <button class="btn btn-primary" onclick="sendCommand('right')">⯈</button><br>
                <button class="btn btn-primary" onclick="sendCommand('backward')">⯆</button><br>
              </div>
            </div>
          </div>
        </div>
        <!-- Camera Controls Card -->
        <div class="col-span-6 grid grid-cols-2 gap-6">
          <div class="card-camera shadow-sm">
            <div class="card-camera-header bg-base-300 text-white">Camera Controls</div>
            <div class="card-camera-body text-center">
        <div class="w-half max-w-xs">
                <input type="range" min="0" max="100" value="50" class="range range-secondary" step="25" />
                <div class="flex justify-between px-2.5 mt-2 text-xs">
                <span>|</span>
                <span></span>
                <span></span>
                <span></span>
                <span>|</span>
        </div>
        <div class="flex justify-between px-2.5 mt-2 text-xs">
                <span>0%</span>
                <span></span>
                <span></span>
                <span></span>
                <span>100%</span>
        </div>
        </div><br>
              <div class="control-buttons">
                <button class="btn btn-secondary" onclick="moveCamera('up')">⯅</button><br>
                <button class="btn btn-secondary" onclick="moveCamera('left')">⯇</button>
                <button class="btn btn-error" onclick="sendCommand('reset')">⬤</button>
                <button class="btn btn-secondary" onclick="moveCamera('right')">⯈</button><br>
                <button class="btn btn-secondary" onclick="moveCamera('down')">⯆</button>
              </div>
            </div>
          </div>
        </div>
      </div>
       </div> 
</template>

<style scoped>
.container{
    align-items: center;
    border-radius: 5px;
    display: flex;
    justify-content: center;
    flex-direction: column;
    width: 2000px;

    }
.card-rover{
  padding: 15px;
  display: flex;
  position: center;
  flex-direction: column;
  justify-content: center;
  align-content: center;
  align-items: center;
  flex-wrap: wrap; 
  width: 900px;
}
.card-rover-body{
  padding: 15px;
  display: flex;
  position: center;
  justify-content: space-around;
  align-content: center;
  flex-wrap: wrap;
  width: 400px;
}
.card-camera{
  padding: 15px;
  display: flex;
  position: center;
  flex-direction: column;
  justify-content: center;
  align-content: center;
  align-items: center;
  /* flex-wrap: wrap; */
  width: 900px;
}
.card-camera-body{
  padding: 15px;
  display: flex;
  position: center;
  justify-content: space-around;
  align-content: center;
  /* flex-wrap: wrap; */
  width: 400px;
}
</style>