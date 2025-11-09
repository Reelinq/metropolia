const routeForm = document.querySelector("form")
const addr = document.getElementById("address")
const out = document.getElementById("route-output")
const mapContainer = document.getElementById("map")
const schoolLat = 60.22357
const schoolLon = 24.75822

const map = L.map(mapContainer).setView([schoolLat, schoolLon], 13)
L.tileLayer("https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png", {
  attribution:
    '&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors',
}).addTo(map)

let routeLayer = L.layerGroup().addTo(map)

const geocode = async (address) => {
  const response = await fetch("https://nominatim.openstreetmap.org/search?format=json&q=" + encodeURIComponent(address))
  const data = await response.json()
  return data[0]
}

const getRoute = async (fromLat, fromLon, toLat, toLon) => {
  const proxy = 'https://users.metropolia.fi/~ilkkamtk/proxy.php?url='
  const coordinates = `${fromLon},${fromLat};${toLon},${toLat}`
  const url = `https://router.project-osrm.org/route/v1/driving/${coordinates}?overview=full&geometries=geojson`
  const response = await fetch(proxy + encodeURIComponent(url))
  const data = await response.json()
  return data.routes[0]
}

routeForm.addEventListener("submit", async (e) => {
  e.preventDefault()
  routeLayer.clearLayers()
  out.innerHTML = ''

  const place = await geocode(addr.value.trim())

  if (!place) {
    out.innerHTML = '<p>Address not found. Please try another address.</p>'
    return
  }

  const startLat = parseFloat(place.lat)
  const startLon = parseFloat(place.lon)

  const route = await getRoute(startLat, startLon, schoolLat, schoolLon)
  const routeCoords = route.geometry.coordinates.map(c => [c[1], c[0]])

  L.polyline(routeCoords, { color: '#3388ff', weight: 5 }).addTo(routeLayer)
  map.fitBounds(L.latLngBounds(routeCoords).pad(0.15))

  L.marker([startLat, startLon]).bindPopup('Start').addTo(routeLayer)
  L.marker([schoolLat, schoolLon]).bindPopup('Karaportti 2').addTo(routeLayer)

  const startTime = Date.now()
  const endTime = startTime + (route.duration * 1000)

  out.innerHTML = `<p>Start: ${new Date(startTime).toLocaleString()}</p><p>End: ${new Date(endTime).toLocaleString()}</p>`
})
