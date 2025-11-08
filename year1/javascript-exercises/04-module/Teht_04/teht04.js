const form = document.querySelector("form")
const input = document.getElementById("query")
const results = document.getElementById("results")
if (form && input && results) {
  form.addEventListener("submit", function(e) {
    e.preventDefault()
    const q = input.value.trim()
    if (!q) return
    fetch("https://api.tvmaze.com/search/shows?q=" + encodeURIComponent(q))
      .then(function(res) { return res.json() })
      .then(function(data) {
        results.innerHTML = ""
        for (let i = 0; i < data.length; i = i + 1) {
          const tv = data[i].show
          const art = document.createElement("article")
          const h2 = document.createElement("h2")
          h2.textContent = tv.name
          const a = document.createElement("a")
          a.href = tv.url
          a.target = "_blank"
          a.textContent = "Details"
          const img = document.createElement("img")
          img.src = tv.image && tv.image.medium ? tv.image.medium : "https://placehold.co/210x295?text=Not%20Found"
          img.alt = tv.name
          const summ = document.createElement("div")
          summ.innerHTML = tv.summary || ""
          art.appendChild(h2)
          art.appendChild(a)
          art.appendChild(img)
          art.appendChild(summ)
          results.appendChild(art)
        }
      })
      .catch(function(err) { console.error(err) })
  })
}
