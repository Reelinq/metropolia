function calc(s) {
	if (s.includes("+")) { const p = s.split("+"); return parseInt(p[0]) + parseInt(p[1]) }
	if (s.includes("-")) { const p = s.split("-"); return parseInt(p[0]) - parseInt(p[1]) }
	if (s.includes("*")) { const p = s.split("*"); return parseInt(p[0]) * parseInt(p[1]) }
	if (s.includes("/")) { const p = s.split("/"); return Math.floor(parseInt(p[0]) / parseInt(p[1])) }
	return "Invalid"
}
document.getElementById("start").addEventListener("click", function() {
	const v = document.getElementById("calculation").value
	document.getElementById("result").textContent = calc(v)
})
