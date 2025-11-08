const form = document.getElementById("source")
form.addEventListener("submit", function(e) {
	e.preventDefault()
	const first = form.querySelector("input[name=firstname]").value
	const last = form.querySelector("input[name=lastname]").value
	document.getElementById("target").textContent = "Your name is " + first + " " + last
})
