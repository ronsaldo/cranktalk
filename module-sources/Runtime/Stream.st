Object << #Stream
    slots: {};
    build.

Stream << #PositionableStream
    slots: {#collection . #position . #readLimit };
    build.

Stream ![
close
].

Stream ![
closed
    ^ false
].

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
peekFor: anObject
    | nextObject |
    self atEnd ifTrue: [^ false].
    nextObject := self next.
    anObject = nextObject ifTrue: [^ true].
    position := position - 1.
    ^ false
].

PositionableStream ![
position
    ^ position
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

ReadStream ![
next: readCount
    | result endPosition |
    endPosition := position + readCount min: readLimit.
    result := collection copyFrom: position + 1 to: endPosition.
    position := endPosition.
    ^ result
].

ReadStream ![
copyFrom: startingPosition
    ^ collection copyFrom: startingPosition + 1 to: readLimit.
].

SequenceableCollection ![
readStream
    ^ ReadStream on: self
].

StringStream ![
initialize
    size := 0.
].
