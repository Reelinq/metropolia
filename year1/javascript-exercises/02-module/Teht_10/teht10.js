const candidates = []
const candCount = Number(prompt("Number of candidates?")) || 0
for (let i = 0; i < candCount; i++) candidates.push({ name: prompt("Name for candidate " + (i + 1)), votes: 0 })
if (candidates.length === 0) {
    console.log("No candidates provided")
} else {
    const voters = Number(prompt("Number of voters?")) || 0
    for (let i = 0; i < voters; i++) {
        const v = prompt("Voter " + (i + 1) + ": who do you vote for?")
        if (!v) continue
        const found = candidates.find(c => c.name.toLowerCase() === v.toLowerCase())
        if (found) found.votes++
    }
    candidates.sort((a, b) => b.votes - a.votes)
    console.log("The winner is " + candidates[0].name + " with " + candidates[0].votes + " votes.")
    console.log("results:")
    for (const c of candidates) console.log(c.name + ": " + c.votes + " votes")
}
