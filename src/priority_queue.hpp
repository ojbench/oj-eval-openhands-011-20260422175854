#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {
/**
 * @brief a container like std::priority_queue which is a heap internal.
 * **Exception Safety**: The `Compare` operation might throw exceptions for certain data.
 * In such cases, any ongoing operation should be terminated, and the priority queue should be restored to its original state before the operation began.
 */
template<typename T, class Compare = std::less<T>>
class priority_queue {
        struct Node {
                T val;
                int npl;
                Node *l, *r;
                explicit Node(const T &v) : val(v), npl(0), l(nullptr), r(nullptr) {}
        };

        Node *rt = nullptr;
        size_t sz = 0;
        Compare cmp;

        static int npl(Node *x) { return x ? x->npl : -1; }

        Node *meld(Node *a, Node *b) {
                if (!a) return b;
                if (!b) return a;
                if (cmp(a->val, b->val)) { Node *tmp = a; a = b; b = tmp; }
                Node *newRight = meld(a->r, b);
                a->r = newRight;
                if (npl(a->l) < npl(a->r)) { Node *tmp = a->l; a->l = a->r; a->r = tmp; }
                a->npl = npl(a->r) + 1;
                return a;
        }

        static Node *clone(Node *x) {
                if (!x) return nullptr;
                Node *u = new Node(x->val);
                u->npl = x->npl;
                u->l = clone(x->l);
                u->r = clone(x->r);
                return u;
        }

        static void clear(Node *x) {
                if (!x) return;
                clear(x->l);
                clear(x->r);
                delete x;
        }

public:
	/**
	 * @brief default constructor
	 */
	priority_queue() = default;

	/**
	 * @brief copy constructor
	 * @param other the priority_queue to be copied
	 */
	priority_queue(const priority_queue &other) : rt(clone(other.rt)), sz(other.sz), cmp(other.cmp) {}

	/**
	 * @brief deconstructor
	 */
	~priority_queue() { clear(rt); rt = nullptr; sz = 0; }

	/**
	 * @brief Assignment operator
	 * @param other the priority_queue to be assigned from
	 * @return a reference to this priority_queue after assignment
	 */
	priority_queue &operator=(const priority_queue &other) {
                if (this == &other) return *this;
                Node *newrt = clone(other.rt);
                clear(rt);
                rt = newrt;
                sz = other.sz;
                cmp = other.cmp;
                return *this;
        }

	/**
	 * @brief get the top element of the priority queue.
	 * @return a reference of the top element.
	 * @throws container_is_empty if empty() returns true
	 */
	const T & top() const {
                if (sz == 0) throw container_is_empty();
                return rt->val;
        }

	/**
	 * @brief push new element to the priority queue.
	 * @param e the element to be pushed
	 */
	void push(const T &e) {
                Node *node = new Node(e);
                try {
                        if (rt) {
                                (void)cmp(rt->val, node->val);
                        }
                        Node *newrt = meld(rt, node);
                        rt = newrt;
                        ++sz;
                } catch (...) {
                        delete node;
                        throw runtime_error();
                }
        }

	/**
	 * @brief delete the top element from the priority queue.
	 * @throws container_is_empty if empty() returns true
	 */
	void pop() {
                if (sz == 0) throw container_is_empty();
                Node *old = rt;
                Node *L = rt->l, *R = rt->r;
                try {
                        if (L && R) {
                                (void)cmp(L->val, R->val);
                        }
                        Node *newrt = meld(L, R);
                        rt = newrt;
                        delete old;
                        --sz;
                } catch (...) {
                        throw runtime_error();
                }
        }

	/**
	 * @brief return the number of elements in the priority queue.
	 * @return the number of elements.
	 */
	size_t size() const { return sz; }

	/**
	 * @brief check if the container is empty.
	 * @return true if it is empty, false otherwise.
	 */
	bool empty() const { return sz == 0; }

	/**
	 * @brief merge another priority_queue into this one.
	 * The other priority_queue will be cleared after merging.
	 * The complexity is at most O(logn).
	 * @param other the priority_queue to be merged.
	 */
	void merge(priority_queue &other) {
                if (this == &other || other.sz == 0) return;
                try {
                        if (rt && other.rt) {
                                (void)cmp(rt->val, other.rt->val);
                        }
                        Node *newrt = meld(rt, other.rt);
                        rt = newrt;
                        sz += other.sz;
                        other.rt = nullptr;
                        other.sz = 0;
                } catch (...) {
                        throw runtime_error();
                }
        }
};

}

#endif