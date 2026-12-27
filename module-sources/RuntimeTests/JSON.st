"Number parsing"
[
    self assert: (JSON fromString: '42') = 42.
    self assert: (JSON fromString: '-42') = -42.

    self assert: (JSON fromString: '42.5') = 42.5.
    self assert: (JSON fromString: '-42.5') = -42.5.

    self assert: (JSON fromString: '42.0e+2') = 42.0e2.
] value.

"Identifier parsing"
[
    self assert: (JSON fromString: 'null') = nil.
    self assert: (JSON fromString: 'false') = false.
    self assert: (JSON fromString: 'true') = true.
] value.

"String parsing"
[
    self assert: (JSON fromString: '"Hello World"') = 'Hello World'.
    self assert: (JSON fromString: '"Hello World\\"') = 'Hello World\'.
    self assert: (JSON fromString: '"\"Hello World\""') = '"Hello World"'.
] value.

"Array parsing"
[
    | array |
    array := JSON fromString: '[]'.
    self assert: array size = 0.

    array := JSON fromString: '[ 42 ] '.
    self assert: array size = 1.
    self assert: array first = 42.

    array := JSON fromString: '[ 42, 5] '.
    self assert: array size = 2.
    self assert: array first = 42.
    self assert: array second = 5.
] value.

"Map parsing"
[
    | map |
    map := JSON fromString: '{}'.
    self assert: map size = 0.

    map := JSON fromString: '{ "first": 1 }'.
    self assert: map size = 1.
    self assert: (map at: 'first') = 1.

    map := JSON fromString: '{"first": 1}'.
    self assert: map size = 1.
    self assert: (map at: 'first') = 1.

    map := JSON fromString: '{"first": 1, "second" : 2 }'.
    self assert: map size = 2.
    self assert: (map at: 'first') = 1.
    self assert: (map at: 'second') = 2.
] value.