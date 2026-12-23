package main

import "strings"

type SNode struct {
	payload string
	nextPtr *SNode
}

type ForwardChain struct {
	first *SNode
}

func (f *ForwardChain) AddHead(val string) {
	f.first = &SNode{payload: val, nextPtr: f.first}
}

func (f *ForwardChain) AddTail(val string) {
	node := &SNode{payload: val}
	if f.first == nil {
		f.first = node
		return
	}
	curr := f.first
	for curr.nextPtr != nil {
		curr = curr.nextPtr
	}
	curr.nextPtr = node
}

func (f *ForwardChain) AddAfter(target, val string) bool {
	curr := f.first
	for curr != nil && curr.payload != target {
		curr = curr.nextPtr
	}
	if curr == nil {
		return false
	}
	curr.nextPtr = &SNode{payload: val, nextPtr: curr.nextPtr}
	return true
}

func (f *ForwardChain) AddBefore(target, val string) bool {
	if f.first == nil {
		return false
	}
	if f.first.payload == target {
		f.AddHead(val)
		return true
	}
	curr := f.first
	for curr.nextPtr != nil && curr.nextPtr.payload != target {
		curr = curr.nextPtr
	}
	if curr.nextPtr == nil {
		return false
	}
	curr.nextPtr = &SNode{payload: val, nextPtr: curr.nextPtr}
	return true
}

func (f *ForwardChain) DropHead() bool {
	if f.first == nil {
		return false
	}
	f.first = f.first.nextPtr
	return true
}

func (f *ForwardChain) DropTail() bool {
	if f.first == nil {
		return false
	}
	if f.first.nextPtr == nil {
		f.first = nil
		return true
	}
	curr := f.first
	for curr.nextPtr.nextPtr != nil {
		curr = curr.nextPtr
	}
	curr.nextPtr = nil
	return true
}

func (f *ForwardChain) DropAfter(target string) bool {
	curr := f.first
	for curr != nil && curr.payload != target {
		curr = curr.nextPtr
	}
	if curr == nil || curr.nextPtr == nil {
		return false
	}
	curr.nextPtr = curr.nextPtr.nextPtr
	return true
}

func (f *ForwardChain) DropBefore(target string) bool {
	if f.first == nil || f.first.nextPtr == nil || f.first.payload == target {
		return false
	}
	if f.first.nextPtr.payload == target {
		return f.DropHead()
	}
	curr := f.first
	for curr.nextPtr.nextPtr != nil && curr.nextPtr.nextPtr.payload != target {
		curr = curr.nextPtr
	}
	if curr.nextPtr.nextPtr == nil {
		return false
	}
	curr.nextPtr = curr.nextPtr.nextPtr
	return true
}

func (f *ForwardChain) DropByValue(val string) bool {
	if f.first == nil {
		return false
	}
	if f.first.payload == val {
		return f.DropHead()
	}
	curr := f.first
	for curr.nextPtr != nil && curr.nextPtr.payload != val {
		curr = curr.nextPtr
	}
	if curr.nextPtr == nil {
		return false
	}
	curr.nextPtr = curr.nextPtr.nextPtr
	return true
}

func (f *ForwardChain) IndexOf(val string) int {
	curr := f.first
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

func (f *ForwardChain) Dump() string {
	var out []string
	for curr := f.first; curr != nil; curr = curr.nextPtr {
		out = append(out, curr.payload)
	}
	return strings.Join(out, " ")
}
