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
