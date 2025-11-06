var y = parseInt(prompt('Enter a year:'), 10);
if (isNaN(y)) y = 0;
var isLeap = false;
if (y % 4 !== 0) {
	isLeap = false;
} else if (y % 100 !== 0) {
	isLeap = true;
} else if (y % 400 === 0) {
	isLeap = true;
} else {
	isLeap = false;
}
var text = '';
if (isLeap) text = y + ' is a leap year.';
else text = y + ' is not a leap year.';
document.getElementById('output').innerText = text;
