let start = parseInt(prompt('Enter start year:'), 10);
if (isNaN(start)) start = 0;
let end = parseInt(prompt('Enter end year:'), 10);
if (isNaN(end)) end = 0;
let items = '';
for (let y = start; y <= end; y++) {
	const leap = y % 4 === 0 && (y % 100 !== 0 || y % 400 === 0);
	if (leap) items = items + '<li>' + y + '</li>';
}
document.getElementById('output').innerHTML = '<ul>' + items + '</ul>';
