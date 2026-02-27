<template>
  <div class="dashboard">
    <Sidebar />
    <main class="main">
      <section class="top">
        <SqlEditor v-model="sql" @run="runQuery" />
      </section>
      <section class="bottom">
        <TableView
          :columns="columns"
          :rows="rows"
          :loading="loading"
          :error="error"
        />
      </section>
    </main>
  </div>
</template>

<script setup>
import { ref } from 'vue';
import Sidebar from '../components/Sidebar.vue';
import SqlEditor from '../components/SqlEditor.vue';
import TableView from '../components/TableView.vue';

const sql = ref('SELECT * FROM users;');
const columns = ref(['id', 'name', 'created_at']);
const rows = ref([
  { id: 1, name: 'Alice', created_at: '2026-02-27' },
  { id: 2, name: 'Bob', created_at: '2026-02-27' },
]);
const loading = ref(false);
const error = ref(null);

const API_BASE = 'http://localhost:8080';

const runQuery = async () => {
  loading.value = true;
  error.value = null;

  try {
    const res = await fetch(`${API_BASE}/api/sql`, {
      method: 'POST',
      headers: { 'Content-Type': 'text/plain' },
      body: sql.value.trim(),
    });
    const data = await res.json();
    if (data.error) {
      error.value = data.error;
      return;
    }
    if (Array.isArray(data.columns) && Array.isArray(data.rows)) {
      columns.value = data.columns;
      rows.value = data.rows;
    } else {
      error.value = '后端返回格式异常';
    }
  } catch (e) {
    error.value = '无法连接后端，请确认已启动 AtlasDB API 服务 (localhost:8080)';
  } finally {
    loading.value = false;
  }
};
</script>

<style scoped>
.dashboard {
  display: flex;
  flex: 1;
  min-height: 0;
}

.main {
  flex: 1;
  display: flex;
  flex-direction: column;
  gap: 16px;
  padding: 16px 20px;
  background: #f3f4f6;
  min-height: 0;
}

.top,
.bottom {
  display: flex;
  width: 100%;
}

.top {
  flex: 1;
  min-height: 320px;
}

.bottom {
  flex: 0 0 auto;
  min-height: 200px;
  max-height: 42%;
}
</style>
