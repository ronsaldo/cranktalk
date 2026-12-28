
FormCanvas ![
setForm: aForm
    form := aForm
].

FormCanvas ![
extent
    ^ form extent
].

FormCanvas ![
localBounds
    ^ 0@0 corner: form extent
].