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
