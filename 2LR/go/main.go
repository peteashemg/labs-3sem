package main

import (
	"bufio"
	"errors"
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

// узел связного списка для стека
type StackNode struct {
	val  int
	next *StackNode
}

// стек на связном списке
type Stack struct {
	top  *StackNode
	size int
}

func (s *Stack) Push(value int) {
	node := &StackNode{val: value, next: s.top}
	s.top = node
	s.size++
}

var errEmptyStack = errors.New("стек пуст")

func (s *Stack) Pop() (int, error) {
	if s.top == nil {
		return 0, errEmptyStack
	}
	value := s.top.val
	s.top = s.top.next
	s.size--
	return value, nil
}

func (s *Stack) Peek() (int, error) {
	if s.top == nil {
		return 0, errEmptyStack
	}
	return s.top.val, nil
}

func (s *Stack) Empty() bool {
	return s.top == nil
}

// решение задачи "Бейсбол": возвращает сумму очков; ошибка при неверной операции
func baseballScore(ops []string) (int, error) {
	st := &Stack{}
	for _, op := range ops {
		switch op {
		case "+":
			if st.size < 2 {
				return 0, errors.New("операция '+' требует два предыдущих очка")
			}
			a, _ := st.Pop()
			b, _ := st.Peek()
			st.Push(a)
			st.Push(a + b)
		case "D":
			if st.size < 1 {
				return 0, errors.New("операция 'D' требует предыдущее очко")
			}
			top, _ := st.Peek()
			st.Push(top * 2)
		case "C":
			if st.size < 1 {
				return 0, errors.New("операция 'C' требует предыдущее очко")
			}
			st.Pop()
		default:
			n, err := strconv.Atoi(op)
			if err != nil {
				return 0, fmt.Errorf("неизвестная операция: %s", op)
			}
			st.Push(n)
		}
	}

	total := 0
	for !st.Empty() {
		v, _ := st.Pop()
		total += v
	}
	return total, nil
}

// АТД Множество на срезе (без дубликатов)
type Set struct {
	data []int
}

func (s *Set) Add(value int) {
	if s.Contains(value) {
		return
	}
	s.data = append(s.data, value)
}

func (s *Set) Contains(value int) bool {
	for _, v := range s.data {
		if v == value {
			return true
		}
	}
	return false
}

func (s *Set) Sum() int {
	total := 0
	for _, v := range s.data {
		total += v
	}
	return total
}

func (s *Set) Print() {
	fmt.Print("{")
	for i, v := range s.data {
		if i > 0 {
			fmt.Print(", ")
		}
		fmt.Print(v)
	}
	fmt.Print("}")
}

// Len возвращает количество элементов
func (s *Set) Len() int { return len(s.data) }

// Del удаляет значение; возвращает false, если его не было
func (s *Set) Del(value int) bool {
	for i, v := range s.data {
		if v == value {
			s.data = append(s.data[:i], s.data[i+1:]...)
			return true
		}
	}
	return false
}

// placeParts раскладывает элементы (по убыванию) по корзинам с суммой target (backtracking)
func placeParts(a []int, idx, target int, sums []int, parts [][]int) bool {
	if idx == len(a) {
		return true
	}
	x := a[idx]
	for j := range sums {
		if sums[j]+x > target {
			continue
		}
		// пропускаем симметричные пустые корзины
		if sums[j] == 0 && len(parts[j]) == 0 {
			dup := false
			for p := 0; p < j; p++ {
				if len(parts[p]) == 0 {
					dup = true
					break
				}
			}
			if dup {
				continue
			}
		}
		sums[j] += x
		parts[j] = append(parts[j], x)
		if placeParts(a, idx+1, target, sums, parts) {
			return true
		}
		sums[j] -= x
		parts[j] = parts[j][:len(parts[j])-1]
	}
	return false
}

// partitionIntoEqualSums: разбиение множества на k непересекающихся подмножеств с равной суммой
func partitionIntoEqualSums(s *Set, k int) ([][]int, bool) {
	if k <= 0 {
		return nil, false
	}
	a := append([]int(nil), s.data...)
	total := s.Sum()
	if total%k != 0 || k > len(a) {
		return nil, false
	}
	target := total / k
	sort.Sort(sort.Reverse(sort.IntSlice(a)))
	if len(a) == 0 || a[0] > target {
		return nil, false
	}
	sums := make([]int, k)
	parts := make([][]int, k)
	if !placeParts(a, 0, target, sums, parts) {
		return nil, false
	}
	return parts, true
}

// formatInts печатает срез в виде {a, b, c}
func formatInts(v []int) string {
	parts := make([]string, len(v))
	for i, x := range v {
		parts[i] = strconv.Itoa(x)
	}
	return "{" + strings.Join(parts, ", ") + "}"
}

// все подмножества массива (включая пустое)
func allSubsets(arr []string) [][]string {
	result := [][]string{}
	n := len(arr)
	total := 1 << n
	for mask := 0; mask < total; mask++ {
		subset := []string{}
		for i := 0; i < n; i++ {
			if mask&(1<<i) != 0 {
				subset = append(subset, arr[i])
			}
		}
		result = append(result, subset)
	}
	return result
}

func printSubset(subset []string) {
	fmt.Print("{")
	for i, v := range subset {
		if i > 0 {
			fmt.Print(", ")
		}
		fmt.Print(v)
	}
	fmt.Print("}")
}

// узел бинарного дерева поиска
type TNode struct {
	key         int
	left, right *TNode
}

// бинарное дерево поиска
type BST struct {
	root *TNode
}

func (t *BST) Insert(key int) {
	cur := &t.root
	for *cur != nil {
		if key < (*cur).key {
			cur = &(*cur).left
		} else if key > (*cur).key {
			cur = &(*cur).right
		} else {
			return
		}
	}
	*cur = &TNode{key: key}
}

// значения узлов на "правом крае" дерева (BFS)
func (t *BST) RightView() []int {
	result := []int{}
	if t.root == nil {
		return result
	}
	q := []*TNode{t.root}
	for len(q) > 0 {
		levelSize := len(q)
		for i := 0; i < levelSize; i++ {
			node := q[0]
			q = q[1:]
			if i == levelSize-1 {
				result = append(result, node.key)
			}
			if node.left != nil {
				q = append(q, node.left)
			}
			if node.right != nil {
				q = append(q, node.right)
			}
		}
	}
	return result
}

// хеш-функция методом свёртки
func convolutionHash(key string, mod uint64) uint64 {
	var sum uint64
	var part uint64
	inPart := 0
	for i := 0; i < len(key); i++ {
		part = (part << 8) | uint64(key[i])
		inPart++
		if inPart == 4 {
			sum += part
			part = 0
			inPart = 0
		}
	}
	if inPart > 0 {
		sum += part
	}
	return sum % mod
}

// режим разрешения коллизий
const (
	LinearProbing = 0
	DoubleHashing = 1
)

type HashEntry struct {
	key   string
	value int
	used  bool
}

// хеш-таблица со строковыми ключами
type HashTable struct {
	table []HashEntry
	cap   uint64
	count int
	mode  int
}

func NewHashTable(capacity uint64, mode int) *HashTable {
	return &HashTable{
		table: make([]HashEntry, capacity),
		cap:   capacity,
		mode:  mode,
	}
}

func (h *HashTable) hash1(key string) uint64 {
	return convolutionHash(key, h.cap)
}

func (h *HashTable) hash2(key string) uint64 {
	return convolutionHash(key, h.cap) | 1
}

func (h *HashTable) probe(key string, i uint64) uint64 {
	if h.mode == LinearProbing {
		return (h.hash1(key) + i) % h.cap
	}
	return (h.hash1(key) + i*h.hash2(key)) % h.cap
}

func (h *HashTable) Insert(key string, value int) {
	for i := uint64(0); i < h.cap; i++ {
		idx := h.probe(key, i)
		if !h.table[idx].used {
			h.table[idx] = HashEntry{key: key, value: value, used: true}
			h.count++
			return
		}
		if h.table[idx].key == key {
			h.table[idx].value = value
			return
		}
	}
}

func (h *HashTable) Find(key string) (int, bool) {
	for i := uint64(0); i < h.cap; i++ {
		idx := h.probe(key, i)
		if !h.table[idx].used {
			return 0, false
		}
		if h.table[idx].key == key {
			return h.table[idx].value, true
		}
	}
	return 0, false
}

// узел двусвязного списка для LRU
type LRUNode struct {
	key, value int
	prev, next *LRUNode
}

// LRU-кэш: двусвязный список + хеш-таблица, операции за O(1)
type LRUCache struct {
	capacity   int
	count      int
	head, tail *LRUNode
	m          map[int]*LRUNode
}

func NewLRUCache(cap int) *LRUCache {
	return &LRUCache{capacity: cap, m: make(map[int]*LRUNode)}
}

func (c *LRUCache) removeNode(node *LRUNode) {
	if node.prev != nil {
		node.prev.next = node.next
	} else {
		c.head = node.next
	}
	if node.next != nil {
		node.next.prev = node.prev
	} else {
		c.tail = node.prev
	}
	node.prev = nil
	node.next = nil
}

func (c *LRUCache) pushFront(node *LRUNode) {
	node.prev = nil
	node.next = c.head
	if c.head != nil {
		c.head.prev = node
	}
	c.head = node
	if c.tail == nil {
		c.tail = node
	}
}

func (c *LRUCache) moveToFront(node *LRUNode) {
	if node == c.head {
		return
	}
	c.removeNode(node)
	c.pushFront(node)
}

func (c *LRUCache) Set(key, value int) {
	if node, ok := c.m[key]; ok {
		node.value = value
		c.moveToFront(node)
		return
	}
	if c.capacity <= 0 {
		return
	}
	if c.count == c.capacity {
		old := c.tail
		delete(c.m, old.key)
		c.removeNode(old)
		c.count--
	}
	node := &LRUNode{key: key, value: value}
	c.pushFront(node)
	c.m[key] = node
	c.count++
}

func (c *LRUCache) Get(key int) (int, bool) {
	node, ok := c.m[key]
	if !ok {
		return 0, false
	}
	c.moveToFront(node)
	return node.value, true
}

func main() {
	sc := bufio.NewScanner(os.Stdin)

	// Шаг 1: Бейсбол
	fmt.Println("=== Шаг 1: Бейсбол ===")
	fmt.Print("введите количество операций: ")
	sc.Scan()
	n1, _ := strconv.Atoi(sc.Text())
	ops := []string{}
	fmt.Printf("введите %d операций (число, +, D, C):\n", n1)
	for i := 0; i < n1; i++ {
		sc.Scan()
		ops = append(ops, sc.Text())
	}
	if score, err := baseballScore(ops); err != nil {
		fmt.Println("ERR:", err)
	} else {
		fmt.Println("сумма очков:", score)
	}

	// Шаг 2: разбиение множества
	fmt.Println()
	fmt.Println("=== Шаг 2: Разбиение множества ===")
	s := &Set{}
	fmt.Print("введите количество чисел: ")
	sc.Scan()
	n2, _ := strconv.Atoi(sc.Text())
	fmt.Printf("введите %d чисел:\n", n2)
	for i := 0; i < n2; i++ {
		sc.Scan()
		v, _ := strconv.Atoi(sc.Text())
		s.Add(v)
	}
	fmt.Print("множество: ")
	s.Print()
	fmt.Println()

	any := false
	for k := 2; k <= s.Len(); k++ {
		parts, ok := partitionIntoEqualSums(s, k)
		if !ok {
			continue
		}
		any = true
		fmt.Printf("разбиение на %d части (сумма каждой %d):\n", k, s.Sum()/k)
		for p, part := range parts {
			fmt.Printf("  подмножество %d: %s\n", p+1, formatInts(part))
		}
	}
	if !any {
		fmt.Println("ERR: разбиение невозможно")
	}

	// Шаг 3: все подмножества массива
	fmt.Println()
	fmt.Println("=== Шаг 3: Подмножества массива ===")
	fmt.Print("введите количество элементов: ")
	sc.Scan()
	n3, _ := strconv.Atoi(sc.Text())
	arr := []string{}
	fmt.Printf("введите %d элементов:\n", n3)
	for i := 0; i < n3; i++ {
		sc.Scan()
		arr = append(arr, sc.Text())
	}
	for _, sub := range allSubsets(arr) {
		printSubset(sub)
		fmt.Println()
	}

	// Шаг 4: правый вид дерева
	fmt.Println()
	fmt.Println("=== Шаг 4: Правый вид дерева ===")
	tree := &BST{}
	fmt.Print("введите количество ключей: ")
	sc.Scan()
	n4, _ := strconv.Atoi(sc.Text())
	fmt.Printf("введите %d ключей:\n", n4)
	for i := 0; i < n4; i++ {
		sc.Scan()
		k, _ := strconv.Atoi(sc.Text())
		tree.Insert(k)
	}
	fmt.Print("правый вид: ")
	for i, v := range tree.RightView() {
		if i > 0 {
			fmt.Print(", ")
		}
		fmt.Print(v)
	}
	fmt.Println()

	// Шаг 5: хеш-таблица (свёртка)
	fmt.Println()
	fmt.Println("=== Шаг 5: Хеш-таблица ===")
	fmt.Print("введите количество пар ключ-значение: ")
	sc.Scan()
	n5, _ := strconv.Atoi(sc.Text())
	ht := NewHashTable(16, LinearProbing)
	ht2 := NewHashTable(16, DoubleHashing)
	fmt.Printf("введите %d пар (ключ значение):\n", n5)
	for i := 0; i < n5; i++ {
		sc.Scan()
		parts := []string{}
		cur := ""
		for _, ch := range sc.Text() {
			if ch == ' ' || ch == '\t' {
				if cur != "" {
					parts = append(parts, cur)
					cur = ""
				}
			} else {
				cur += string(ch)
			}
		}
		if cur != "" {
			parts = append(parts, cur)
		}
		if len(parts) >= 2 {
			v, _ := strconv.Atoi(parts[1])
			ht.Insert(parts[0], v)
			ht2.Insert(parts[0], v)
		}
	}
	fmt.Print("введите ключ для поиска (линейное пробирование): ")
	sc.Scan()
	q := sc.Text()
	if v, ok := ht.Find(q); ok {
		fmt.Println(q, "->", v)
	} else {
		fmt.Println(q, "не найден")
	}
	fmt.Print("введите ключ для поиска (двойное хеширование): ")
	sc.Scan()
	q = sc.Text()
	if v, ok := ht2.Find(q); ok {
		fmt.Println(q, "(double) ->", v)
	} else {
		fmt.Println(q, "(double) не найден")
	}

	// Шаг 6: LRU-кэш
	fmt.Println()
	fmt.Println("=== Шаг 6: LRU-кэш ===")
	fmt.Print("введите ёмкость кэша: ")
	sc.Scan()
	cap, _ := strconv.Atoi(sc.Text())
	cache := NewLRUCache(cap)
	fmt.Print("введите количество команд: ")
	sc.Scan()
	n6, _ := strconv.Atoi(sc.Text())
	fmt.Printf("введите %d команд (set k v / get k):\n", n6)
	for i := 0; i < n6; i++ {
		sc.Scan()
		parts := []string{}
		cur := ""
		for _, ch := range sc.Text() {
			if ch == ' ' || ch == '\t' {
				if cur != "" {
					parts = append(parts, cur)
					cur = ""
				}
			} else {
				cur += string(ch)
			}
		}
		if cur != "" {
			parts = append(parts, cur)
		}
		if len(parts) == 0 {
			continue
		}
		if parts[0] == "set" && len(parts) >= 3 {
			k, _ := strconv.Atoi(parts[1])
			v, _ := strconv.Atoi(parts[2])
			cache.Set(k, v)
			fmt.Printf("set(%d, %d)\n", k, v)
		} else if parts[0] == "get" && len(parts) >= 2 {
			k, _ := strconv.Atoi(parts[1])
			if v, ok := cache.Get(k); ok {
				fmt.Printf("get(%d) -> %d\n", k, v)
			} else {
				fmt.Printf("get(%d) -> промах\n", k)
			}
		}
	}
}
