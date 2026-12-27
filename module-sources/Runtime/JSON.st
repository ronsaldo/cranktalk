Object << #JSON
    slots: {};
    build.

Object << #JSONReader
    slots: {#readStream};
    build.

JSON class ![
fromString: aString
    ^ self fromStream: aString readStream
].

JSON class ![
fromStream: aStream
    ^ (JSONReader on: aStream) next
].

JSONReader class ![
on: aReadStream
    ^ self new on: aReadStream; yourself
].

JSONReader ![
on: aReadStream
    readStream := aReadStream.
].

JSONReader ![
consumeWhitespaces
    [readStream atEnd not and: [ readStream peek isSeparator]]
        whileTrue: [readStream next].
].

JSONReader ![
next
    ^ self parseValue
].

JSONReader ![
parseValue
    | c |
    self consumeWhitespaces.
    readStream atEnd ifTrue: [
        self error: 'Invalid json input.'
    ].

    c := readStream peek.
    (c = $- or: [c isDigit]) ifTrue: [
        ^ self parseNumber
    ].

    ^ nil
].

JSONReader ![
parseIntegerPart
    readStream peekFor: $-.

    [readStream atEnd not and: [readStream peek isDigit]] whileTrue: [
        readStream next
    ].
].

JSONReader ![
parseFractionalPart
    [readStream atEnd not and: [readStream peek isDigit]] whileTrue: [
        readStream next
    ].
].

JSONReader ![
parseExponent
    readStream peekFor: $-; peekFor: $+.
    [readStream atEnd not and: [readStream peek isDigit]] whileTrue: [
        readStream next
    ].
].

JSONReader ![
parseNumber
    | startPosition isFloat numberString |
    startPosition := readStream position.
    self parseIntegerPart.

    "Fractional part"
    isFloat := false.
    (readStream peekFor: $.) ifTrue: [
        isFloat := true.
        self parseFractionalPart.
        ((readStream peekFor: $e) or: [readStream peekFor: $E]) ifTrue: [
            self parseExponent
        ]
    ].

    numberString := readStream copyFrom: startPosition.
    ^ isFloat
        ifTrue: [Float parseString: numberString]
        ifFalse: [Integer parseString: numberString]
].
