package main

import "strings"

type FifoQueue struct {
	frontNode *SNode
	rearNode  *SNode
}

func (q *FifoQueue) Enqueue(val string) {
	node := &SNode{payload: val}
	if q.rearNode == nil {
		q.frontNode, q.rearNode = node, node
		return
	}
	q.rearNode.nextPtr = node
	q.rearNode = node
}

func (q *FifoQueue) Dequeue() string {
	if q.frontNode == nil {
		return "ERR_EMPTY"
	}
	res := q.frontNode.payload
	q.frontNode = q.frontNode.nextPtr
	if q.frontNode == nil {
		q.rearNode = nil
	}
	return res
}

func (q *FifoQueue) FrontItem() string {
	if q.frontNode == nil {
		return "ERR_EMPTY"
	}
	return q.frontNode.payload
}

func (q *FifoQueue) Dump() string {
	var out []string
	for curr := q.frontNode; curr != nil; curr = curr.nextPtr {
		out = append(out, curr.payload)
	}
	return strings.Join(out, " ")
}
