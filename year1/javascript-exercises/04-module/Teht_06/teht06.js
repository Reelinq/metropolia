const form = document.querySelector("form")
const term = document.getElementById("term")
const results = document.getElementById("results")
if (form && term && results) {
  form.addEventListener("submit", async function(e) {
    e.preventDefault()
    const q = term.value.trim()
    if (!q) return
    try {
      const res = await fetch("https://api.chucknorris.io/jokes/search?query=" + encodeURIComponent(q))
      const data = await res.json()
      results.innerHTML = ""
      const list = data.result || []
      for (let i = 0; i < list.length; i = i + 1) {
        const art = document.createElement("article")
        const p = document.createElement("p")
        p.textContent = list[i].value
        art.appendChild(p)
        results.appendChild(art)
      }
    } catch (err) { console.error(err) }
  })
}
