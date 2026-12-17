import { defineConfig } from 'vite';

export default defineConfig({
  // Relative paths make the built website usable on GitHub Pages and inside Capacitor.
  base: './',
  build: {
    rollupOptions: { input: { student: 'index.html', admin: 'admin.html' } },
    outDir: 'dist',
    emptyOutDir: true
  }
});
