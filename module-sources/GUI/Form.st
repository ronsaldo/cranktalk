Form class ![
extent: anExtent depth: aDepth
    | width height bits |
    width := anExtent x.
    height := anExtent y.
    bits := ByteArray new: width*height*(aDepth // 8).
    ^ Form new
        width: width;
        height: height;
        depth: aDepth;
        bits: bits;
        yourself
].

Form ![
width: anInteger
    width := anInteger
].

Form ![
height: anInteger
    height := anInteger
].

Form ![
depth: anInteger
    depth := anInteger
].

Form ![
bits: aByteArray
    bits := aByteArray
].

Form ![
extent
    ^ width @ height
].

Form ![
boundingBox
    ^ Rectangle origin: 0@0 corner: width @ height
].
