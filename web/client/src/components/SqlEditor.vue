<template>
  <div class="sql-editor">
    <header class="editor-header">
      <span>SQL 编辑器</span>
      <button class="run-btn" type="button" @click="onRunClick">执行 SQL</button>
    </header>
    <textarea
      class="editor-textarea"
      spellcheck="false"
      placeholder="SELECT * FROM users;"
      :value="modelValue"
      @input="onInput"
    ></textarea>
  </div>
</template>

<script setup>
const props = defineProps({
  modelValue: {
    type: String,
    default: '',
  },
});

const emit = defineEmits(['update:modelValue', 'run']);

const onInput = (event) => {
  const target = event.target;
  emit('update:modelValue', target.value);
};

const onRunClick = () => {
  emit('run');
};
</script>

<style scoped>
.sql-editor {
  display: flex;
  flex-direction: column;
  width: 100%;
  height: 100%;
  min-height: 280px;
  border-radius: 10px;
  background: #111827;
  color: #e5e7eb;
  padding: 12px 14px;
}

.editor-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  font-size: 13px;
  margin-bottom: 6px;
}

.run-btn {
  padding: 4px 10px;
  border-radius: 999px;
  border: none;
  background: #2563eb;
  color: #ffffff;
  font-size: 12px;
  cursor: pointer;
}

.run-btn:hover {
  background: #1d4ed8;
}

.editor-textarea {
  flex: 1;
  min-height: 220px;
  width: 100%;
  box-sizing: border-box;
  resize: vertical;
  border-radius: 6px;
  border: 1px solid #374151;
  background: #020617;
  color: #e5e7eb;
  padding: 10px 12px;
  font-family: SFMono-Regular, Menlo, Monaco, Consolas, 'Liberation Mono',
    'Courier New', monospace;
  font-size: 14px;
  line-height: 1.5;
}
</style>
