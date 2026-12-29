"Point accessing and construction"
Point ![
x
    ^ x
].

Point ![
y
    ^ y
].

Point class ![
x: x y: y
    ^ self basicNew
        setX: x setY: y;
        yourself
].

Point ![
setX: xValue setY: yValue 
    x := xValue.
    y := yValue.
].

Point ![
printOn: aStream
    aStream
        nextPut: $(;
        print: x;
        nextPut: $@;
        print: y;
        nextPut: $)
].

Number ![
@ other
    ^ Point x: self y: other
].

"Testing"
Object ![
isPoint
    ^ false
].

"Testing"
Point ![
isPoint
    ^ true
].

"Point arithmetic"
Point ![
+ arg
    ^ (x + arg x) @ (y + arg y)
].

Point ![
- arg
    ^ (x - arg x) @ (y - arg y)
].

Point ![
* arg
    ^ (x * arg x) @ (y * arg y)
].

Point ![
/ arg
    ^ (x / arg x) @ (y / arg y)
].

Point ![
// arg
    ^ (x // arg x) @ (y // arg y)
].

Point ![
<= aPoint
    ^ x <= aPoint x and: [y <= aPoint y]
].

Point ![
normalized
    | l |
    l := ((x*x) + (y*y)) sqrt.
    ^ (x / l) @ (y / l)
].

Point ![
min: aPoint
    ^ (x min: aPoint x) @ (y min: aPoint y)
].

Point ![
max: aPoint
    ^ (x max: aPoint x) @ (y max: aPoint y)
].

Point ![
min: minPoint max: maxPoint
    ^ (self min: minPoint) max: maxPoint
].

Point ![
ceiling
    ^ x ceiling @ y ceiling
].

Point ![
floor
    ^ x floor @ y floor
].

Point ![
truncated
    ^ x truncated @ y truncated
].
