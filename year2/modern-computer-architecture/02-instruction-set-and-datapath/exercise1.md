## Task: Write a program that computes M0 = (M0 * M1 + M2) * (M3 + M2 * M1) + M2

For purpose of making this easier for everyone, I am splitting the parenthesis content into own variables.

`x = (M0 * M1 + M2)` `y = (M3 + M2 * M1)` `M0 = x * y + M2`

Now we can calculate the variables on its own and not get crazy.

Starting with x: `x = (M0 * M1 + M2)`

```
PUSH M0 -> PUSH M1 -> MUL -> PUSH M2 -> ADD
```

Then y: `y = (M3 + M2 * M1)`
```
PUSH M2 -> PUSH M1 -> MUL -> PUSH M3 -> ADD
```

Now the rest: `M0 = x * y + M2`
```
MUL -> PUSH M2 -> ADD
```
(We do not need to add separate 'PUSH x' and 'PUSH y' instructions, as those are already inside the stack from previous instructions)

And of course we can not forget to save our final result
`POP M0`

We can also write it all as one big command, which would be more compact, but harder to read.
```
PUSH M0 -> PUSH M1 -> MUL -> PUSH M2 -> ADD -> PUSH M2 -> PUSH M1 -> MUL -> PUSH M3 -> ADD -> MUL -> PUSH M2 -> ADD -> POP M0
```
# EXERCISE 1
## Task: Write a program that computes M0 = (M0 * M1 + M2) * (M3 + M2 * M1) + M2

For purpose of making this easier for everyone, I am splitting the parenthesis content into own variables.

`x = (M0 * M1 + M2)` `y = (M3 + M2 * M1)` `M0 = x * y + M2`

Now we can calculate the variables on its own and not get crazy.

Starting with x: `x = (M0 * M1 + M2)`

```
PUSH M0 -> PUSH M1 -> MUL -> PUSH M2 -> ADD
```

Then y: `y = (M3 + M2 * M1)`
```
PUSH M2 -> PUSH M1 -> MUL -> PUSH M3 -> ADD
```

Now the rest: `M0 = x * y + M2`
```
MUL -> PUSH M2 -> ADD
```
(We do not need to add separate 'PUSH x' and 'PUSH y' instructions, as those are already inside the stack from previous instructions)

And of course we can not forget to save our final result
`POP M0`

We can also write it all as one big command, which would be more compact, but harder to read.
```
PUSH M0 -> PUSH M1 -> MUL -> PUSH M2 -> ADD -> PUSH M2 -> PUSH M1 -> MUL -> PUSH M3 -> ADD -> MUL -> PUSH M2 -> ADD -> POP M0
```
