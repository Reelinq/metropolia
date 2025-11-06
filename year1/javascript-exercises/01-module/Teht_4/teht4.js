var name = prompt('Enter student name:');
if (name === null) name = '';
var r = Math.floor(Math.random() * 4) + 1;
var house = '';
if (r == 1) {
	house = 'Gryffindor';
} else if (r == 2) {
	house = 'Slytherin';
} else if (r == 3) {
	house = 'Hufflepuff';
} else {
	house = 'Ravenclaw';
}
document.getElementById('output').innerText = name + ', you are ' + house + '.';
