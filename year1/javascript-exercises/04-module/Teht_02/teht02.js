const form = document.querySelector("form")
const input = document.getElementById("query")
if (form && input) {
  form.addEventListener("submit", function(e) {
    e.preventDefault()
    const q = input.value.trim()
    if (!q) return
    fetch("https://api.tvmaze.com/search/shows?q=" + encodeURIComponent(q))
      .then(function(res) { return res.json() })
      .then(function(data) { console.log(data) })
      .catch(function(err) { console.error(err) })
  })
}
