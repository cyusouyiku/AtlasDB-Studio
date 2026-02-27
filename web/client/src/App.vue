<template>
  <div class="app-root">
    <div class="shell">
      <header class="shell-header">
        <div class="title">AtlasDB 控制台</div>
        <div class="subtitle">轻量级内核 · 内嵌 SQL 工作台</div>
      </header>
      <Dashboard />
    </div>
  </div>
</template>

<script setup>
import Dashboard from './views/Dashboard.vue';
</script>

<style scoped>
.app-root {
  height: 100vh;
  display: flex;
  justify-content: center;
  align-items: center;
  padding: 24px;
  box-sizing: border-box;
  background: radial-gradient(circle at top left, #1d4ed8 0, #f5f7fb 38%, #e5e7eb 100%);
  color: #1f2933;
  font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', sans-serif;
}

.shell {
  width: 100%;
  max-width: 1400px;
  height: 100%;
  max-height: 85vh;
  min-height: 520px;
  display: flex;
  flex-direction: column;
  border-radius: 16px;
  background: #f9fafb;
  box-shadow:
    0 18px 45px rgba(15, 23, 42, 0.25),
    0 0 0 1px rgba(148, 163, 184, 0.35);
  overflow: hidden;
}

.shell-header {
  padding: 14px 20px 10px;
  border-bottom: 1px solid rgba(148, 163, 184, 0.4);
  background: linear-gradient(90deg, rgba(15, 23, 42, 0.96), rgba(30, 64, 175, 0.92));
  color: #e5e7eb;
}

.title {
  font-size: 16px;
  font-weight: 600;
}

.subtitle {
  margin-top: 2px;
  font-size: 12px;
  color: #cbd5f5;
}
</style>
