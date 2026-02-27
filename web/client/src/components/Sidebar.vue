<template>
  <aside class="sidebar">
    <header class="sidebar-header">AtlasDB</header>
    <section class="sidebar-section">
      <div class="section-title">表列表</div>
      <ul class="table-list">
        <li v-for="table in tables" :key="table" class="table-item">
          {{ table }}
        </li>
      </ul>
    </section>
  </aside>
</template>

<script setup>
const tables = ['users', 'orders', 'products'];
</script>

<style scoped>
.sidebar {
  width: 220px;
  background: radial-gradient(circle at top, #111827 0, #020617 55%, #020617 100%);
  color: #e5e7eb;
  display: flex;
  flex-direction: column;
  padding: 18px 14px;
}

.sidebar-header {
  font-size: 19px;
  font-weight: 600;
  margin-bottom: 16px;
  letter-spacing: 0.04em;
}

.sidebar-section {
  flex: 1;
}

.section-title {
  font-size: 13px;
  text-transform: uppercase;
  letter-spacing: 0.08em;
  color: #6b7280;
  margin-bottom: 8px;
}

.table-list {
  list-style: none;
  padding: 0;
  margin: 0;
}

.table-item {
  padding: 6px 8px;
  border-radius: 4px;
  font-size: 14px;
  cursor: default;
  transition: background 0.15s ease, color 0.15s ease, transform 0.1s ease;
}

.table-item:hover {
  background: rgba(55, 65, 81, 0.85);
  transform: translateX(2px);
}
</style>
