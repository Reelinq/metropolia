if (confirm("Should I calculate the square root?")) {
  const n = Number(prompt("Enter a number:"))
  if (n < 0) document.getElementById("output").innerText = "The square root is not calculated."
  else document.getElementById("output").innerText = Math.sqrt(n)
} else {
  document.getElementById("output").innerText = "The square root is not calculated."
}
