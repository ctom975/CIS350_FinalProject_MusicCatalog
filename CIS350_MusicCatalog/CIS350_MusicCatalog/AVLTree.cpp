#include "AVLTree.h"

AVLTree::AVLTree()
{
	// Doesn't need anything here
}

AVLTree::~AVLTree()
{
	// Complexities:
	// - Time: O(n)

	delete_tree(root); // O(n)
}

// Getters
AVLNode* AVLTree::get_root() const
{
	// Complexities:
	// - Time: O(1)

	return root;
}
int AVLTree::get_size() const
{
	// Complexities:
	// - Time: O(1)

	return size;
}

// Setters
void AVLTree::set_root(AVLNode* r)
{
	// Complexities:
	// - Time: O(1)

	root = r;
}
void AVLTree::set_size(int s)
{
	// Complexities:
	// - Time: O(1)

	size = s;
}

// Utilities
bool AVLTree::contains(string excerpt_name)
{
	// Complexities:
	// - Time: O(log n)

	// Check if the tree contains a node with the specified Excerpt name
	AVLNode* w = find_node(excerpt_name); // O(log n)
	return (w != nullptr && w->get_name() == excerpt_name); // O(1)
}

void AVLTree::delete_tree(AVLNode* w)
{
	// Complexities:
	// - Time: O(n)

	// Recursively delete all nodes in the tree --> O(n)
	if (w != nullptr)
	{
		delete_tree(w->get_left());
		delete_tree(w->get_right());
		delete w;
	}
}

void AVLTree::make_child(AVLNode* p, AVLNode* c, bool is_left)
{
	// Complexities:
	// - Time: O(1)

	// Set node c as the child of node p
	if (p != nullptr)
	{
		if (is_left)
		{
			// c becomes left child of p
			p->set_left(c);
		}
		else
		{
			// c becomes right child of p
			p->set_right(c);
		}
	}
	if (c != nullptr)
	{
		// p becomes parent of c if c is a node
		c->set_parent(p);
	}
}

// BST functions
bool AVLTree::is_empty() const
{
	// Complexities:
	// - Time: O(1)

	// Tree is empty when root is null
	return root == nullptr;
}
int AVLTree::get_height(AVLNode* w) const
{
	// Complexities:
	// - Time: O(1)

	if (w == nullptr)
	{
		// Height of a null node is -1
		return -1;
	}

	return w->get_height();
}
AVLNode* AVLTree::add_node(string name)
{
	// Complexities:
	// - Time: O(log n)

	// Find the node with the name, if it exists
	AVLNode* w = find_node(name); // O(log n)

	// Create new node
	AVLNode* x = new AVLNode(name); // O(1)

	// Make new node child of found node, if it exists
	if (w == nullptr)
	{
		// Empty tree. New node becomes root
		set_root(x); // O(1)
	}
	else
	{
		make_child(w, x, w->get_name() > name); // O(1)
	}
	set_size(get_size() + 1); // O(1)

	// Rebalance all ancestors of new node
	if (x->get_parent() != nullptr)
	{
		rebalance_ancestors(x->get_parent()); // O(log n)
	}

	// Return new node
	return x; // O(1)
}
AVLNode* AVLTree::find_node(string name)
{
	// Complexities:
	// - Time: O(log n)

	AVLNode* w = get_root();	// Current node
	AVLNode* z = nullptr;		// Found node

	// While current node is not none and name not found
	while (w != nullptr && w->get_name() != name) // Worst case: Traverse all the way down the tree. Therefore O(log n)
	{
		z = w;

		// Search for either left or right child
		w = (w->get_name() > name) ? w->get_left() : w->get_right();
	}

	// Returns the last visited node in search (If name found, will be node with name)
	return (w == nullptr) ? z : w;
}

// AVL Functions
AVLNode* AVLTree::get_tallest_child(AVLNode* w)
{
	// Complexities:
	// - Time: O(1)

	// Get height of left and right child
	int h_left = get_height(w->get_left()); // O(1)
	int h_right = get_height(w->get_right()); // O(1)

	// Return whichever child has highest height (Favor left child)
	return (h_left >= h_right) ? w->get_left() : w->get_right(); // O(1)
}
bool AVLTree::is_balanced(AVLNode* w)
{
	// Complexities:
	// - Time: O(1)

	// height(right child) - height(left child)
	return abs(get_height(w->get_right()) - get_height(w->get_left())) <= 1;
}
void AVLTree::reset_height(AVLNode* w)
{
	// Complexities:
	// - Time: O(1)

	w->set_height(max(get_height(w->get_left()), get_height(w->get_right())) + 1);
}
AVLNode* AVLTree::rebalance(AVLNode* w)
{
	// Complexities:
	// - Time: O(1)

	// Root node of subtree rooted at w
	AVLNode* r = w; // O(1)

	if (r == nullptr)
	{
		return nullptr;
	}

	// Get tallest child of w and y
	AVLNode* y = get_tallest_child(r); // O(1)
	AVLNode* x = get_tallest_child(y); // O(1)

	// Single Rotation: r, y, x form a straight line
	if ((r->get_left() == y && y->get_left() == x) || (r->get_right() == y && y->get_right() == x))
	{
		// Rotate once left or right
		single_rotation(y, w); // O(1)

		// y becomes new root
		r = y;
	}

	// Double Rotation: r, y, x form a bend (< or >)
	else if ((r->get_left() == y && y->get_right() == x) || (r->get_right() == y && y->get_left() == x))
	{
		// Rotate twice
		double_rotation(x, y, w); // O(1)

		// x becomes new root
		r = x;
	}

	// Return new root of subtree
	return r;
}
void AVLTree::rebalance_ancestors(AVLNode* w)
{
	// Complexities:
	// - Time: O(log n)

	while (w != nullptr) // Worst case: w is leaf node, so must travel all the way up. Therefore O(log n)
	{
		AVLNode* x = w->get_parent();	// O(1)
		int old_height = get_height(w); // O(1)

		if (is_balanced(w))
		{
			// Already balanced. Reset the height of w
			reset_height(w); // O(1)
		}
		else
		{
			// Unbalanced. Reblanace w
			w = rebalance(w); // O(1)

			if (x == nullptr)
			{
				// w has no parent. Therefore, it should be root of tree
				set_root(w); // O(1)
			}
		}

		// Used to break out of loop early. If height changed, w becomes its parent.
		w = (old_height == get_height(w) ? nullptr : x); // O(1)
	}
}
void AVLTree::single_rotation(AVLNode* y, AVLNode* z)
{
	// Complexities:
	// - Time: O(1)

	if (z->get_left() == y)
	{
		// Rotate right
		AVLNode* x = y->get_right();	// Right child of y
		AVLNode* p = z->get_parent();	// Parent of z

		// z becomes right child of y
		make_child(y, z, false); // O(1)

		// x becomes left child of z
		make_child(z, x, true); // O(1)

		// y becomes child of p
		make_child(p, y, p != nullptr && p->get_left() == z); // O(1)
	}
	else
	{
		// Rotate left
		AVLNode* x = y->get_left();	// Left child of y
		AVLNode* p = z->get_parent();	// Parent of z

		// z becomes right child of y
		make_child(y, z, true); // O(1)

		// x becomes left child of z
		make_child(z, x, false); // O(1)

		// y becomes child of p
		make_child(p, y, p != nullptr && p->get_left() == z); // O(1)
	}

	// Recalculate heights of all affected nodes up the tree
	AVLNode* w = z;
	while (w != nullptr)
	{
		reset_height(w); // O(1)
		w = w->get_parent(); // O(1)
	}
}
void AVLTree::double_rotation(AVLNode* x, AVLNode* y, AVLNode* z)
{
	// Complexities:
	// - Time: O(1)

	single_rotation(x, y); // O(1)
	single_rotation(x, z); // O(1)
}