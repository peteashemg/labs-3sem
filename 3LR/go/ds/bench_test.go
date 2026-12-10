package ds

import "testing"

const benchN = 10000

func BenchmarkArrayPushBack(b *testing.B) {
	for i := 0; i < b.N; i++ {
		a := NewArray()
		for j := 0; j < benchN; j++ {
			a.PushBack(j)
		}
	}
}

func BenchmarkLinkedListPushBack(b *testing.B) {
	for i := 0; i < b.N; i++ {
		l := NewLinkedList()
		for j := 0; j < benchN; j++ {
			l.PushBack(j)
		}
	}
}

func BenchmarkStackPushPop(b *testing.B) {
	for i := 0; i < b.N; i++ {
		s := NewStack()
		for j := 0; j < benchN; j++ {
			s.Push(j)
		}
		for j := 0; j < benchN; j++ {
			_, _ = s.Pop()
		}
	}
}

func BenchmarkQueueEnqueueDequeue(b *testing.B) {
	for i := 0; i < b.N; i++ {
		q := NewQueue()
		for j := 0; j < benchN; j++ {
			q.Enqueue(j)
		}
		for j := 0; j < benchN; j++ {
			_, _ = q.Dequeue()
		}
	}
}

func BenchmarkHashTableInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		h := NewHashTable()
		for j := 0; j < benchN; j++ {
			h.Insert(j, j)
		}
	}
}

func BenchmarkHashTableFind(b *testing.B) {
	h := NewHashTable()
	for j := 0; j < benchN; j++ {
		h.Insert(j, j)
	}
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		for j := 0; j < benchN; j++ {
			_, _ = h.Find(j)
		}
	}
}

func BenchmarkBinaryTreeInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		t := NewBinaryTree()
		for j := 0; j < benchN; j++ {
			t.Insert((j * 7919) % benchN)
		}
	}
}
