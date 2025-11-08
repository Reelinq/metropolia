const aEl = document.getElementById("num1")
const bEl = document.getElementById("num2")
const opEl = document.getElementById("operation")
const res = document.getElementById("result")
const btn = document.getElementById("start")
btn.addEventListener("click", function() {
	const a = parseInt(aEl.value) || 0
	const b = parseInt(bEl.value) || 0
	const op = opEl.value
	let r = ""
	if (op === "add") r = a + b
	else if (op === "sub") r = a - b
	else if (op === "multi") r = a * b
	else if (op === "div") r = (b === 0) ? "Error" : Math.floor(a / b)
	res.textContent = r
})
