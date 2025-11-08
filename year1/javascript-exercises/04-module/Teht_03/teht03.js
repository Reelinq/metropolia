const form = document.querySelector("form")
const input = document.getElementById("query")
const results = document.getElementById("results")
if (form && input && results) {
  form.addEventListener("submit", function(e) {
    e.preventDefault()
    const query = input.value.trim()
    if (!query) return
    fetch("https://api.tvmaze.com/search/shows?q=" + encodeURIComponent(query))
      .then(function(res) { return res.json() })
      .then(function(data) {
        results.innerHTML = ""
        for (let i = 0; i < data.length; i = i + 1) {
          const tvShow = data[i]
          const tv = tvShow.show
          const art = document.createElement("article")
          const h2 = document.createElement("h2")
          h2.textContent = tv.name
          const a = document.createElement("a")
          a.href = tv.url
          a.target = "_blank"
          a.textContent = "Details"
          const img = document.createElement("img")
          img.src = tvShow.show.image?.medium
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
