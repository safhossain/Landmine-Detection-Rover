<script>
var localstream;
var stream;
export default {
  name: "camera",
  data(){
    return{
      showLabel: true,
      streamButton: 'Turn On',
      turnoff: false,
    }
  },
  methods:{
    toggleState(){
      if(this.streamButton == 'Turn On'){
        this.init();
        this.streamButton = 'Turn Off';
      }else if(this.streamButton == 'Turn Off'){
        localstream.getVideoTracks()[0].stop();
        localstream.getTracks().forEach(track => track.stop())
        this.showLabel = true;
        document.getElementById("video").style.display = "none";
        this.streamButton = 'Turn On';
      }
    },

    init(){
          if("mediaDevices" in navigator && "getUserMedia" in navigator.mediaDevices){
            navigator.mediaDevices.getUserMedia({video: true}).then( stream =>{
            const  videoPlayer = document.querySelector("video");
              videoPlayer.srcObject = stream;
                localstream = stream;
              videoPlayer.play();
              this.showLabel = false;
              document.getElementById("video").style.display = "flex";
            });
          }else{
            alert("Error: camera not working.");
          }
    },
    beforeMount(){
    },
  }
}

</script>

<template>
<div class="card">
    <!-- card-xl card-border bg-base-100 w-96  shadow-sm -->
  <div class="card-body">
    <!--  items-center text-center -->
    <h2 class="card-title">Live Camera Feed</h2>
    <div class="stream-placeholder bg-dark text-white" id="holder" v-if="showLabel"></div>
    <video id="video" autoplay class="feed"></video>
    <Button class="streambutton" v-on:click="toggleState();">{{streamButton}}</Button>

    </div>
  </div>

</template>

<style scoped>
.card{
  padding: 15px;
  display: flex;
  position: center;
  flex-direction: column;
  justify-content: center;
  align-content: center;
  align-items: center;
  /* flex-wrap: wrap; */
  width: 1200px;
}
.card-body{
  padding: 15px;
  display: flex;
  position: center;
  justify-content: space-around;
  align-content: center;
  /* flex-wrap: wrap; */
  width: 500px;
}
.stream-placeholder{
  padding: 15px;
  display: flex;
  position: center;
  justify-content: center;
  align-content: center;
  /* flex-wrap: wrap; */
  width: 100%;
  max-width: 500px;
  background: #000;
  color: #fff;
  height: 350px;
}
.streambutton{
    margin: 5px;
    background-color: #10aed6c9;
    border-radius: 2px;
    border-color: #d7fcf9;
    position: center;
    justify-content: center;
    align-self: flex-end; 
    cursor: pointer;
    }

    .camera{
      align-items: center;
      flex-direction: column;
      display: flex;
      justify-content: space-evenly;
      h3{
        padding-left: 30px;
        padding-right: 30px;
        align-self: center;
      }
    }
    .feed{
      display: block;
      width: 100%;
      max-width: 500px;
    }
</style>