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
        self error: 'Invalid JSON input.'
    ].

    c := readStream peek.
    c = $[ ifTrue: [
        ^ self parseArray
    ].
    c = ${ ifTrue: [
        ^ self parseDictionary
    ].
    (c = $- or: [c isDigit]) ifTrue: [
        ^ self parseNumber
    ].
    c = $" ifTrue: [
        ^ self parseString
    ].
    c isLetter ifTrue: [
        ^ self parseIdentifier
    ].
    self error: 'Invalid JSON input.'
].

JSONReader ![
parseArray
    | array |
    readStream peekFor: $[.
    self consumeWhitespaces.
    (readStream peekFor: $]) ifTrue: [^ #() ].

    array := OrderedCollection new.

    [readStream atEnd not ] whileTrue: [
        | value |
        value := self parseValue.
        array add: value.
        self consumeWhitespaces.
        (readStream peekFor: $]) ifTrue: [    
            ^ array asArray
        ].

        (readStream peekFor: $,) ifFalse: [
            self error: 'Expected json array comma'
        ]
    ].

    self error: 'Incomplete JSON array'
].

JSONReader ![
parseDictionary
    | dictionary |
    dictionary := Dictionary new.

    readStream peekFor: ${.
    self consumeWhitespaces.
    (readStream peekFor: $}) ifTrue: [^ dictionary ].

    [readStream atEnd not ] whileTrue: [
        | key value |
        key := self parseValue.
        self consumeWhitespaces.

        (readStream peekFor: $:) ifFalse: [
            self error: 'Expected json dictionary element colon'
        ].

        value := self parseValue.
        self consumeWhitespaces.

        dictionary at: key put: value.

        (readStream peekFor: $}) ifTrue: [    
            ^ dictionary
        ].

        (readStream peekFor: $,) ifFalse: [
            self error: 'Expected json dictionary comma'
        ]
    ].

    self error: 'Incomplete JSON dictionary'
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


JSONReader ![
parseIdentifier
    | startPosition identifier |
    startPosition := readStream position.
    [readStream atEnd not and: [readStream peek isLetter]] whileTrue: [
        readStream next
    ].

    identifier := readStream copyFrom: startPosition.
    identifier = 'false' ifTrue: [ ^ false ].
    identifier = 'true' ifTrue: [ ^ true ].
    identifier = 'null' ifTrue: [ ^ nil ].

    self error: 'Unsupported json identifier ' , identifier
].

JSONReader ![
parseCharacterInto: stringStream
    | c |
    c := readStream next.
    c = $\ ifTrue: [
        self parseEscapedCharacterInto: stringStream
    ] ifFalse: [
        stringStream nextPut: c
    ]
].

JSONReader ![
parseCharacterHexInto: stringStream
    self error: 'TODO: hex escaped characters'
].

JSONReader ![
parseEscapedCharacterInto: stringStream
    | c |
    c := readStream next.
    c = $" ifTrue: [ ^ stringStream nextPut: c ].
    c = $\ ifTrue: [ ^ stringStream nextPut: c ].
    c = $/ ifTrue: [ ^ stringStream nextPut: c ].
    c = $b ifTrue: [ ^ stringStream nextPut: Character backspace ].
    c = $f ifTrue: [ ^ stringStream nextPut: Character newPage ].
    c = $n ifTrue: [ ^ stringStream nextPut: Character lf ].
    c = $r ifTrue: [ ^ stringStream nextPut: Character cr ].
    c = $t ifTrue: [ ^ stringStream nextPut: Character tab ].
    c = $u ifTrue: [ ^ self parseCharacterHexInto: stringStream ].
    self error: 'Unsupported escape character \' , c asString
].

JSONReader ![
parseString
    | startPosition stringStream |
    readStream peekFor: $".

    startPosition := readStream position.
    stringStream := StringStream new.
    [readStream atEnd not and: [readStream peek ~= $"]] whileTrue: [
        self parseCharacterInto: stringStream.
    ].

    (readStream peekFor: $") ifFalse: [
        self error: 'Incomplete json string literal.'
    ].

    ^ stringStream asString
].