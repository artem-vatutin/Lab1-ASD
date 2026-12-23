package main

import (
	"fmt"
	"strconv"
	"strings"
)

type TreeNode struct {
	key        int
	leftChild  *TreeNode
	rightChild *TreeNode
}

type CompleteBinTree struct {
	rootNode  *TreeNode
	nodeTotal int
}

func (t *CompleteBinTree) InsertKey(k int) {
	fresh := &TreeNode{key: k}
	t.nodeTotal++
	if t.rootNode == nil {
		t.rootNode = fresh
		return
	}
	pathMask := 1
	for (pathMask << 1) <= t.nodeTotal {
		pathMask <<= 1
	}
	pathMask >>= 1

	curr := t.rootNode
	for pathMask > 1 {
		if (t.nodeTotal & pathMask) != 0 {
			curr = curr.rightChild
		} else {
			curr = curr.leftChild
		}
		pathMask >>= 1
	}
	if (t.nodeTotal & 1) != 0 {
		curr.rightChild = fresh
	} else {
		curr.leftChild = fresh
	}
}

func (t *CompleteBinTree) SearchKey(k int) bool {
	if t.rootNode == nil {
		return false
	}
	q := []*TreeNode{t.rootNode}
	for len(q) > 0 {
		curr := q[0]
		q = q[1:]
		if curr.key == k {
			return true
		}
		if curr.leftChild != nil {
			q = append(q, curr.leftChild)
		}
		if curr.rightChild != nil {
			q = append(q, curr.rightChild)
		}
	}
	return false
}

func (t *CompleteBinTree) VerifyComplete() bool {
	if t.rootNode == nil {
		return true
	}
	q := []*TreeNode{t.rootNode}
	nullSeen := false
	for len(q) > 0 {
		curr := q[0]
		q = q[1:]
		if curr == nil {
			nullSeen = true
		} else {
			if nullSeen {
				return false
			}
			q = append(q, curr.leftChild, curr.rightChild)
		}
	}
	return true
}

func (t *CompleteBinTree) VerifyFull() bool {
	if t.rootNode == nil {
		return true
	}
	q := []*TreeNode{t.rootNode}
	for len(q) > 0 {
		curr := q[0]
		q = q[1:]
		hasL := curr.leftChild != nil
		hasR := curr.rightChild != nil
		if hasL != hasR {
			return false
		}
		if hasL {
			q = append(q, curr.leftChild)
		}
		if hasR {
			q = append(q, curr.rightChild)
		}
	}
	return true
}

func (t *CompleteBinTree) DumpLevelOrder() string {
	if t.rootNode == nil {
		return ""
	}
	var out []string
	q := []*TreeNode{t.rootNode}
	for len(q) > 0 {
		curr := q[0]
		q = q[1:]
		out = append(out, strconv.Itoa(curr.key))
		if curr.leftChild != nil {
			q = append(q, curr.leftChild)
		}
		if curr.rightChild != nil {
			q = append(q, curr.rightChild)
		}
	}
	return strings.Join(out, " ")
}

func (t *CompleteBinTree) PrintVisual(node *TreeNode, indent int) {
	if node == nil {
		return
	}
	if node.rightChild != nil {
		t.PrintVisual(node.rightChild, indent+4)
	}
	if indent > 0 {
		fmt.Print(strings.Repeat(" ", indent))
	}
	fmt.Println(node.key)
	if node.leftChild != nil {
		t.PrintVisual(node.leftChild, indent+4)
	}
}
