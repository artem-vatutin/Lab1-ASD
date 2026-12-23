package main

import "strings"

type DNode struct {
	payload string
	nextPtr *DNode
	prevPtr *DNode
}

type BidirectionalChain struct {
	first *DNode
	last  *DNode
}

func (b *BidirectionalChain) AddHead(val string) {
	node := &DNode{payload: val}
	if b.first == nil {
		b.first, b.last = node, node
		return
	}
	node.nextPtr = b.first
	b.first.prevPtr = node
	b.first = node
}

func (b *BidirectionalChain) AddTail(val string) {
	node := &DNode{payload: val}
	if b.last == nil {
		b.first, b.last = node, node
		return
	}
	node.prevPtr = b.last
	b.last.nextPtr = node
	b.last = node
}

func (b *BidirectionalChain) AddAfter(target, val string) bool {
	curr := b.first
	for curr != nil && curr.payload != target {
		curr = curr.nextPtr
	}
	if curr == nil {
		return false
	}
	if curr == b.last {
		b.AddTail(val)
		return true
	}
	node := &DNode{payload: val, prevPtr: curr, nextPtr: curr.nextPtr}
	curr.nextPtr.prevPtr = node
	curr.nextPtr = node
	return true
}

func (b *BidirectionalChain) AddBefore(target, val string) bool {
	curr := b.first
	for curr != nil && curr.payload != target {
		curr = curr.nextPtr
	}
	if curr == nil {
		return false
	}
	if curr == b.first {
		b.AddHead(val)
		return true
	}
	node := &DNode{payload: val, nextPtr: curr, prevPtr: curr.prevPtr}
	curr.prevPtr.nextPtr = node
	curr.prevPtr = node
	return true
}

func (b *BidirectionalChain) DropHead() bool {
	if b.first == nil {
		return false
	}
	b.first = b.first.nextPtr
	if b.first != nil {
		b.first.prevPtr = nil
	} else {
		b.last = nil
	}
	return true
}

func (b *BidirectionalChain) DropTail() bool {
	if b.last == nil {
		return false
	}
	b.last = b.last.prevPtr
	if b.last != nil {
		b.last.nextPtr = nil
	} else {
		b.first = nil
	}
	return true
}

func (b *BidirectionalChain) DropAfter(target string) bool {
	curr := b.first
	for curr != nil && curr.payload != target {
		curr = curr.nextPtr
	}
	if curr == nil || curr.nextPtr == nil {
		return false
	}
	victim := curr.nextPtr
	curr.nextPtr = victim.nextPtr
	if victim.nextPtr != nil {
		victim.nextPtr.prevPtr = curr
	} else {
		b.last = curr
	}
	return true
}

func (b *BidirectionalChain) DropBefore(target string) bool {
	curr := b.first
	for curr != nil && curr.payload != target {
		curr = curr.nextPtr
	}
	if curr == nil || curr.prevPtr == nil {
		return false
	}
	victim := curr.prevPtr
	curr.prevPtr = victim.prevPtr
	if victim.prevPtr != nil {
		victim.prevPtr.nextPtr = curr
	} else {
		b.first = curr
	}
	return true
}

func (b *BidirectionalChain) DropByValue(val string) bool {
	curr := b.first
	for curr != nil && curr.payload != val {
		curr = curr.nextPtr
	}
	if curr == nil {
		return false
	}
	if curr == b.first {
		return b.DropHead()
	}
	if curr == b.last {
		return b.DropTail()
	}
	curr.prevPtr.nextPtr = curr.nextPtr
	curr.nextPtr.prevPtr = curr.prevPtr
	return true
}

func (b *BidirectionalChain) IndexOf(val string) int {
	curr := b.first
	pos := 0
	for curr != nil {
		if curr.payload == val {
			return pos
		}
		curr = curr.nextPtr
		pos++
	}
	return -1
}

func (b *BidirectionalChain) Dump() string {
	var out []string
	for curr := b.first; curr != nil; curr = curr.nextPtr {
		out = append(out, curr.payload)
	}
	return strings.Join(out, " ")
}
