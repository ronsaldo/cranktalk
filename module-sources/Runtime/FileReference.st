Object << #AbstractFileReference
    slots: {#path};
    build.

AbstractFileReference << #FileReference
    slots: {};
    build.

String ![
asFileReference
    ^ FileReference path: self
].

FileReference class ![
path: newPath
    ^ self new setPath: newPath.
].

FileReference ![
setPath: newPath
    path := newPath
].

FileReference ![
basename
    ^ path basename
].

FileReference ![
binaryContents
    ^ BinaryFileStream readWholeFileAsByteArray: path
].

FileReference ![
contents
    ^ BinaryFileStream readWholeFileAsString: path
].

FileReference ![
fullName
    ^ path
].

FileReference ![
parent
    ^ path dirname asFileReference
].

FileReference ![
printOn: aStream
    aStream nextPutAll: 'File @ '; nextPutAll: path
].