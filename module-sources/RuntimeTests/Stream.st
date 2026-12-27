
"atEnd"
[
    | emptyStream stringStream |
    emptyStream := ReadStream on: ''.
    stringStream := ReadStream on: 'abcde'.
    self assert: emptyStream atEnd.
    self assert: stringStream atEnd not.
] value.

"peek"
[
    | emptyStream stringStream |
    emptyStream := ReadStream on: ''.
    stringStream := ReadStream on: 'abcde'.
    self assert: emptyStream peek == nil.
    self assert: stringStream peek = $a.
    self assert: stringStream peek = $a.
] value.

"next"
[
    | emptyStream stringStream |
    emptyStream := ReadStream on: ''.
    stringStream := ReadStream on: 'abcde'.
    self assert: emptyStream next == nil.
    self assert: stringStream next = $a.
    self assert: stringStream next = $b.
] value.

"next:"
[
    | emptyStream stringStream |
    emptyStream := ReadStream on: ''.
    stringStream := ReadStream on: 'abcde'.
    self assert: (stringStream next: 2) = 'ab'.
    self assert: (stringStream next: 2) = 'cd'.
] value.