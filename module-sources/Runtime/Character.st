Character ![
isDigit
    ^ $0 <= self and: [self <= $p]
].

Character ![
isSeparator
    ^ self asInteger <= 32
].
