var times = parseInt(prompt('How many dice rolls?'), 10);
if (isNaN(times) || times < 0) times = 0;
var sum = 0;
for (var i = 0; i < times; i++) {
	var roll = Math.floor(Math.random() * 6) + 1;
	sum = sum + roll;
}
document.getElementById('output').innerText = 'Rolled ' + times + ' dice. Sum of results: ' + sum;
