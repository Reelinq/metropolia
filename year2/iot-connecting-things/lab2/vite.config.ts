import { defineConfig } from "vite"

export default defineConfig({
	root: "public",
	publicDir: false,
	server: {
		proxy: {
			"/api": "http://localhost:3000",
		},
	},
})
