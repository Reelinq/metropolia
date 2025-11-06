var dice = parseInt(prompt("Number of dice:"), 10)
if (isNaN(dice) || dice < 0) dice = 0
var target = parseInt(prompt("Target sum of eyes:"), 10)
if (isNaN(target)) target = 0
var trials = 10000
var hits = 0
for (var t = 0; t < trials; t++) {
    var sum = 0
    for (var d = 0; d < dice; d++) {
        var roll = Math.floor(Math.random() * 6) + 1
        sum = sum + roll
    }
    if (sum === target) hits = hits + 1
}
var prob = (hits / trials) * 100
document.getElementById("output").innerText = "Probability to get sum " + target + " with " + dice + " dice is " + prob.toFixed(2) + "% (estimated with " + trials + " trials)"
