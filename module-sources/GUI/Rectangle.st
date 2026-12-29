Point ![
corner: aCorner
    ^ Rectangle origin: self corner: aCorner
].

Point ![
extent: anExtent
    ^ Rectangle origin: self corner: self + anExtent
].

Rectangle class ![
center: aCenter halfExtent: aHalfExtent
    ^ self basicNew setPoint: aCenter - aHalfExtent point: aCenter + aHalfExtent
].

Rectangle class ![
origin: anOrigin corner: aCorner
    ^ self basicNew setPoint: anOrigin point: aCorner
].

Rectangle class ![
merging: aListOfRectangles
    | minX minY maxX maxY |
    minX := minY := Float infinity.
    maxX := maxY := Float negativeInfinity.

    aListOfRectangles do: [:each |
        | origin corner |
        origin := each origin.
        corner := each corner.

        minX := minX min: origin x.
        minY := minY min: origin y.

        maxX := maxX max: corner x.
        maxY := maxY max: corner y.
    ].

    ^ minX @ minY corner: maxX @ maxY
].

Rectangle ![
setPoint: anOrigin point: aCorner
    origin := anOrigin.
    corner := aCorner.
].

Rectangle ![
extent
    ^ corner - origin
].

Rectangle ![
halfExtent
    ^ self extent / (2@2)
].

Rectangle ![
center
    ^ origin + self halfExtent
].

Rectangle ![
corner
    ^ corner
].

Rectangle ![
origin
    ^ origin
].

Rectangle ![
containsPoint: aPoint
    ^ origin <= aPoint and: [aPoint <= corner]
].

Rectangle ![
intersects: aRectangle
    "Method from Pharo"
    | rOrigin rCorner |
	rOrigin := aRectangle origin.
	rCorner := aRectangle corner.
	rCorner x <= origin x ifTrue: [ ^ false ].
	rCorner y <= origin y ifTrue: [ ^ false ].
	rOrigin x >= corner x ifTrue: [ ^ false ].
	rOrigin y >= corner y ifTrue: [ ^ false ].
	^ true
].

Rectangle ![
printOn: aStream
    aStream print: origin; nextPutAll: ' corner: '; print: corner 
]