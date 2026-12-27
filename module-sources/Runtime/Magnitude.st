Magnitude ![
<= aMagnitude
    ^ (self > aMagnitude) not
].

Magnitude ![
= aMagnitude
    ^ self subclassResponsibility
].

Magnitude ![
>= aMagnitude
	^aMagnitude <= self
].
