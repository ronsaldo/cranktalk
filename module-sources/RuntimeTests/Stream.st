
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
