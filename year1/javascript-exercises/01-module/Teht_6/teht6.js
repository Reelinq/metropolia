if (confirm('Should I calculate the square root?')) {
    var n = parseFloat(prompt('Enter a number:'));
    if (isNaN(n)) {
        document.getElementById('output').innerText = 'Not a number';
    } else if (n < 0) {
        document.getElementById('output').innerText = 'The square root of a negative number is not defined';
    } else {
        document.getElementById('output').innerText = 'Square root: ' + Math.sqrt(n);
    }
} else {
    document.getElementById('output').innerText = 'The square root is not calculated.';
}
