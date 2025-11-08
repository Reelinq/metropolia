fetch("https://api.chucknorris.io/jokes/random")
  .then(function(res) { return res.json() })
  .then(function(data) {
    console.log(data.value)
  }).catch(function(err) { console.error(err) })
