#include "AVLNode.h"

// Constructor
AVLNode::AVLNode()
{
	
}
AVLNode::AVLNode(string n)
{
	// Complexities:
	// - Time: O(1)
	name = n;
}

// Getters
string AVLNode::get_name() const
{
	// Complexities:
	// - Time: O(1)
	return name;
}
int AVLNode::get_height() const
{
	// Complexities:
	// - Time: O(1)
	return height;
}
AVLNode* AVLNode::get_parent() const
{
	// Complexities:
	// - Time: O(1)
	return parent;
}
AVLNode* AVLNode::get_left() const
{
	// Complexities:
	// - Time: O(1)
	return left_child;
}
AVLNode* AVLNode::get_right() const
{
	// Complexities:
	// - Time: O(1)
	return right_child;
}

// Setters
void AVLNode::set_height(int h)
{
	// Complexities:
	// - Time: O(1)
	height = h;
}
void AVLNode::set_parent(AVLNode* p)
{
	// Complexities:
	// - Time: O(1)
	parent = p;
}
void AVLNode::set_left(AVLNode* l)
{
	// Complexities:
	// - Time: O(1)
	left_child = l;
}
void AVLNode::set_right(AVLNode* r)
{
	// Complexities:
	// - Time: O(1)
	right_child = r;
}