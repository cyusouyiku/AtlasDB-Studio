<template>
  <div class="table-view">
    <header class="table-header">
      <span>查询结果</span>
      <span v-if="loading" class="status">执行中...</span>
      <span v-else class="status muted">共 {{ rows.length }} 行</span>
    </header>
    <div v-if="error" class="error-box">
      {{ error }}
    </div>
    <div class="table-wrapper">
      <table>
        <thead>
          <tr>
            <th v-for="col in columns" :key="col">{{ col }}</th>
          </tr>
        </thead>
        <tbody>
          <tr v-for="(row, idx) in rows" :key="idx">
            <td v-for="col in columns" :key="col">{{ row[col] }}</td>
          </tr>
        </tbody>
      </table>
    </div>
  </div>
</template>

<script setup>
const props = defineProps({
  columns: {
    type: Array,
    default: () => [],
  },
  rows: {
    type: Array,
    default: () => [],
  },
  loading: {
    type: Boolean,
    default: false,
  },
  error: {
    type: String,
    default: null,
  },
});
</script>

<style scoped>
.table-view {
  display: flex;
  flex-direction: column;
  width: 100%;
  flex: 1;
  min-height: 0;
  border-radius: 10px;
  background: #ffffff;
  padding: 12px 14px;
  border: 1px solid #e5e7eb;
  box-shadow: 0 1px 3px rgba(0, 0, 0, 0.06);
}

.table-header {
  font-size: 14px;
  font-weight: 600;
  margin-bottom: 8px;
  color: #374151;
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.status {
  font-size: 12px;
}

.status.muted {
  color: #6b7280;
}

.error-box {
  margin-bottom: 8px;
  padding: 6px 10px;
  border-radius: 6px;
  background: #fef2f2;
  color: #b91c1c;
  font-size: 12px;
}

.table-wrapper {
  flex: 1;
  min-height: 140px;
  max-height: 280px;
  overflow: auto;
}

table {
  width: 100%;
  border-collapse: collapse;
  font-size: 14px;
}

th,
td {
  padding: 10px 14px;
  border-bottom: 1px solid #e5e7eb;
  text-align: left;
}

th {
  background: #f3f4f6;
  font-weight: 600;
  color: #374151;
}
</style>
