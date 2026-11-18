# Queries on PQTrees that avoid enumerating their orders: exact counts,
# membership of an order, equality and inclusion of the sets of orders.
# The leaves of PQTree(n) are 1..n, the dummy leaf n+1 cuts the cyclic orders.

"""
    orders_big(t)

Exact number of linear orders of `t`, as a `BigInt`: `orders(t)` is an `Int64`
and overflows beyond 20 leaves. It is `2^CNodeCount(t)` times the factorials of
`pnodeChildCounts(t)`.
"""
function orders_big(t)
    count = big(2)^Int(CNodeCount(t))
    for k in pnodeChildCounts(t)
        count *= factorial(big(Int(k)))
    end
    return count
end

"""
    isadmitted(t, order)

Whether `order`, a permutation of the leaves `1:n` (dummy leaf excluded), is one
of the linear orders of `t`.
"""
isadmitted(t, order::AbstractVector{<:Integer}) = admits(t, vec32(Vector{Int}(order)))

"""
    restrictions(t)

Consecutivity constraints, as vectors of leaf indices (the dummy leaf `n+1`
may occur), whose PC-tree is `t`.
"""
function restrictions(t)
    sets = Vector{Vector{Int}}()
    for s in getRestrictions(t, Int32(-1))
        body = strip(String(s), ['{', '}'])
        isempty(body) || push!(sets, parse.(Int, split(body, ',')))
    end
    return sets
end

"""
    sametree(t1, t2)

Whether `t1` and `t2`, on the same leaves, represent the same set of orders
(their canonical representations are equal).
"""
sametree(t1, t2) = LeafCount(t1) == LeafCount(t2) && String(canonicalID(t1)) == String(canonicalID(t2))

"""
    issubtree(t1, t2)

Whether every order of `t1` is an order of `t2`: the restrictions of `t2`,
applied to a copy of `t1`, remove no order.
"""
function issubtree(t1, t2)
    LeafCount(t1) == LeafCount(t2) || return false
    c = copy(t1)
    before = orders_big(c)
    for S in restrictions(t2)
        makeConsecutive(c, vec32(S)) || return false
    end
    return orders_big(c) == before
end
