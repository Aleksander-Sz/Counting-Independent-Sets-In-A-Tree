class Node:
    def __init__(self, id: int) -> None:
        self.id = id
        self.children: list[Node] = []

def count_is(node: Node, dp):
    if dp[node.id] > 0:
        return dp[node.id]

    first_total = second_total = 1
    for child in node.children:
        first_total *= count_is(child, dp)
        for gchild in child.children:
            second_total *= count_is(gchild, dp)
    
    result = first_total + second_total
    dp[node.id] = result

    return result

def main():
    node0 = Node(0)
    node1 = Node(1)
    node2 = Node(2)
    node3 = Node(3)
    node4 = Node(4)
    node5 = Node(5)

    root = node0
    root.children = [node1]
    node1.children = [node2, node3]
    node3.children = [node4, node5]
    dp = [0] * 6

    print(count_is(root, dp))

if __name__ == "__main__":
    main()