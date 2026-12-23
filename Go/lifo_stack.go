package main

import "strings"

type LifoStack struct {
	topNode *SNode
}

func (s *LifoStack) PushItem(val string) {
	s.topNode = &SNode{payload: val, nextPtr: s.topNode}
}

func (s *LifoStack) PopItem() string {
	if s.topNode == nil {
		return "ERR_EMPTY"
	}
	res := s.topNode.payload
	s.topNode = s.topNode.nextPtr
	return res
}

func (s *LifoStack) PeekItem() string {
	if s.topNode == nil {
		return "ERR_EMPTY"
	}
	return s.topNode.payload
}

func (s *LifoStack) Dump() string {
	var out []string
	for curr := s.topNode; curr != nil; curr = curr.nextPtr {
		out = append(out, curr.payload)
	}
	return strings.Join(out, " ")
}
