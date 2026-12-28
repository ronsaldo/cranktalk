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

FileReference ![
asFileReference
    ^ self
].


FileReference class ![
path: newPath
    ^ self new setPath: newPath.
].

FileReference ![
path
    ^ path
].

FileReference ![
setPath: newPath
    path := newPath
].

FileReference ![
= other
    ^ self class == other class and: [path = other path]
].

FileReference ![
hash
    ^ self class hash bitXor: path hash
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

FileReference ![
resolve: aRelativePath
    ^ (path joinPath: aRelativePath path) asFileReference
].