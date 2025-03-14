<script setup>
import Navbar from './components/Navbar.vue';
import Cameras from './components/Cameras.vue';
import Controls from './components/Controls.vue'
import Livestream from './components/livestream.vue';
</script>

<template>
  <Navbar msg="Landmine Detection Robot" /> 
  <Cameras />
  <Controls />
  <!-- <livestream /> -->
</template>

<style scoped>
</style>
