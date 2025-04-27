<script setup>

const refreshRate = 100;
    const output = document.getElementById('output');

    setInterval(getGamepadState, refreshRate);

    function getGamepadState() {

        // Returns up to 4 gamepads.
        const gamepads = navigator.getGamepads();

        // We take the first one, for simplicity
        const gamepad = gamepads[0];

        // Escape if no gamepad was found
        if (!gamepad) {
            console.log('No gamepad found.');
            return;
        }

        // Filter out only the buttons which are pressed
        const pressedButtons = gamepad.buttons
            .map((button, id) => ({id, button}))
            .filter(isPressed);

        // Print the pressed buttons to our HTML
        for (const button of pressedButtons) {
            console.log(button);
            log(`Button ${button.id} was pressed.`)
        }

    }

    function isPressed({button: {pressed}}) {
        return !!pressed;
    }

    function log(message) {
        const date = new Date().toISOString();
        output.innerHTML += `${date}: ${message}\n`;
    }

</script>

<template>
      <!-- Rover & Camera Controls -->
       <div class="grid grid-cols-2 gap-6">
        <!-- Rover Controls Card -->
        <!-- <div class="col-span-6 grid grid-cols-2 gap-6"> -->
          <div class="card-rover shadow-sm">
            <div class="card-rover-header bg-base-300 text-white">Rover Controls</div>
            <div class="card-rover-body text-center" id="buttonControls">
              <div class="control-buttons">
                <button class="btn btn-primary" onclick="sendCommand('forward')">⯅</button><br>
                <button class="btn btn-primary" onclick="sendCommand('left')">⯇</button>
                <button class="btn btn-error" onclick="sendCommand('stop')">■</button>
                <button class="btn btn-primary" onclick="sendCommand('right')">⯈</button><br>
                <button class="btn btn-primary" onclick="sendCommand('backward')">⯆</button>
              </div>
            </div>
          </div>
                  <!-- Camera Controls Card -->
          <div class="card-camera shadow-sm">
            <div class="card-camera-header bg-base-300 text-white">Camera Controls</div>
            <div class="card-camera-body text-center" id="cameraControls">
              <div class="control-buttons">
                <div class="control-buttons">
                <button class="btn btn-secondary" onclick="moveCamera('up')">⯅</button><br>
                <button class="btn btn-secondary" onclick="moveCamera('left')">⯇</button>
                <button class="btn btn-error" onclick="sendCommand('reset')">⬤</button>
                <button class="btn btn-secondary" onclick="moveCamera('right')">⯈</button><br>
                <button class="btn btn-secondary" onclick="moveCamera('down')">⯆</button>
              </div><br>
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
            </div>
          </div>
        </div>
        </div>
        <!-- </div> -->
      <!-- </div> -->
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
  width: 700px;
}
.card-rover-body{
  padding: 15px;
  display: flex;
  position: center;
  justify-content: space-around;
  align-content: center;
  flex-wrap: wrap;
  width: 300px;
}
.card-camera{
  padding: 15px;
  display: flex;
  position: left;
  flex-direction: column;
  justify-content: left;
  align-content: left;
  align-items: left;
  flex-wrap: wrap; 
  width: 700px;
}
.card-camera-body{
  padding: 15px;
  display: flex;
  position: left;
  justify-content: space-around;
  align-content: left;
  flex-wrap: wrap;
  width: 300px;
}
</style>