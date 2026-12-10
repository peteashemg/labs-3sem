package ds

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"io"
	"strconv"
	"strings"
)

// Serializable — структура, которую можно сохранить как последовательность int.
type Serializable interface {
	Values() []int
	Load(values []int) error
}

const maxElements = 1 << 28

// SaveText пишет: строка 1 — количество, строка 2 — значения через пробел.
func SaveText(w io.Writer, s Serializable) error {
	vals := s.Values()
	parts := make([]string, len(vals))
	for i, v := range vals {
		parts[i] = strconv.Itoa(v)
	}
	_, err := fmt.Fprintf(w, "%d\n%s\n", len(vals), strings.Join(parts, " "))
	return err
}

// LoadText читает формат, записанный SaveText.
func LoadText(r io.Reader, s Serializable) error {
	br := bufio.NewReader(r)
	var n int
	if _, err := fmt.Fscan(br, &n); err != nil {
		return fmt.Errorf("read count: %w", err)
	}
	if n < 0 || n > maxElements {
		return ErrFormat
	}
	vals := make([]int, n)
	for i := range vals {
		if _, err := fmt.Fscan(br, &vals[i]); err != nil {
			return fmt.Errorf("read value %d: %w", i, err)
		}
	}
	return s.Load(vals)
}

// SaveBinary пишет int64 количество, затем int64 значения (little-endian).
func SaveBinary(w io.Writer, s Serializable) error {
	vals := s.Values()
	if err := binary.Write(w, binary.LittleEndian, int64(len(vals))); err != nil {
		return err
	}
	buf := make([]int64, len(vals))
	for i, v := range vals {
		buf[i] = int64(v)
	}
	return binary.Write(w, binary.LittleEndian, buf)
}

// LoadBinary читает формат, записанный SaveBinary.
func LoadBinary(r io.Reader, s Serializable) error {
	var n int64
	if err := binary.Read(r, binary.LittleEndian, &n); err != nil {
		return fmt.Errorf("read count: %w", err)
	}
	if n < 0 || n > maxElements {
		return ErrFormat
	}
	buf := make([]int64, n)
	if err := binary.Read(r, binary.LittleEndian, buf); err != nil {
		return fmt.Errorf("read values: %w", err)
	}
	vals := make([]int, n)
	for i, v := range buf {
		vals[i] = int(v)
	}
	return s.Load(vals)
}
