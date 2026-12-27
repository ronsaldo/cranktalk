Object << #Stream
    slots: {};
    build.

Stream << #PositionableStream
    slots: {#collection . #position . #readLimit };
    build.

Stream ![
next
    ^self subclassResponsibility
].

PositionableStream << #ReadStream
    slots: {};
    build.

PositionableStream class ![
on: aCollection
    ^ self new on: aCollection; yourself
].

PositionableStream ![
on: aCollection
    collection := aCollection.
    position := 0.
    readLimit := aCollection size.
    self reset.
].

PositionableStream ![
atEnd
    ^ position >= readLimit
].

PositionableStream ![
peek
    | nextObject |
    self atEnd ifTrue: [^ nil].
    nextObject := self next.
    position := position - 1.
    ^ nextObject
].

PositionableStream ![
reset
    position := 0.
].

ReadStream ![
next
    ^ position >= readLimit
        ifTrue: [nil]
        ifFalse: [
            position := position + 1.
            collection at: position
        ]
].
