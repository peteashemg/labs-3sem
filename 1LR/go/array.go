package main

import (
	"strconv"
	"strings"
)

func arrayExec(c *Container, op int, a []string) string {
	switch op {
	case OpMPush:
		if len(a) < 1 {
			return errArgs
		}
		i := len(c.Arr)
		if len(a) > 1 {
			var ok bool
			if i, ok = idx(a[1], len(c.Arr)+1); !ok {
				return errRange
			}
		}
		c.Arr = append(c.Arr, "")
		copy(c.Arr[i+1:], c.Arr[i:])
		c.Arr[i] = a[0]
		return a[0]
	case OpMDel:
		if len(a) < 1 {
			return errArgs
		}
		i, ok := idx(a[0], len(c.Arr))
		if !ok {
			return errRange
		}
		v := c.Arr[i]
		c.Arr = append(c.Arr[:i], c.Arr[i+1:]...)
		return v
	case OpMGet:
		if len(a) < 1 {
			return errArgs
		}
		i, ok := idx(a[0], len(c.Arr))
		if !ok {
			return errRange
		}
		return c.Arr[i]
	case OpMSet:
		if len(a) < 2 {
			return errArgs
		}
		i, ok := idx(a[0], len(c.Arr))
		if !ok {
			return errRange
		}
		c.Arr[i] = a[1]
		return a[1]
	case OpMLen:
		return strconv.Itoa(len(c.Arr))
	}
	return errUnsupported
}

func arrayShow(c *Container) string {
	return "[" + strings.Join(c.Arr, ", ") + "]"
}
