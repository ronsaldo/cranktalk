Character class ![
backspace
    ^ 8 asCharacter
].

Character class ![
tab
    ^ 9 asCharacter
].


Character class ![
lf
    ^ 10 asCharacter
].

Character class ![
newPage
    ^ 12 asCharacter
].

Character class ![
cr
    ^ 13 asCharacter
].

Character ![
isDigit
    ^ $0 <= self and: [self <= $9]
].

Character ![
isLetter
    ^ ($A <= self and: [self <= $Z]) or: [
      ($a <= self and: [self <= $z])
    ]
].

Character ![
isAlphaNumeric
    ^ self isDigit or: [self isLetter]
].

Character ![
isSeparator
    ^ self asInteger <= 32
].

Character ![
printOn: aStream
    aStream nextPut: self
].
