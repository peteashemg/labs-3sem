package ds

import "errors"

var (
	ErrIndex  = errors.New("ds: index out of range")
	ErrEmpty  = errors.New("ds: structure is empty")
	ErrFormat = errors.New("ds: invalid serialized data")
)
