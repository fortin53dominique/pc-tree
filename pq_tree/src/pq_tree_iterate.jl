"""
Generate all permutations of PQTree.
Because the number of permutation can be large, this function returns an iterator object.
Each permutation is returned without the dummy leaf (rotated at the end by currentLeafOrder).
"""
function iterate(pqt::PQTreeAllocated)
    firstEmbedding(pqt)
    perm = currentLeafOrder(pqt, true)
    (perm[1:end-1], nothing)
end
function iterate(pqt::PQTreeAllocated, ::Nothing)
    nextEmbedding(pqt) || return nothing
    perm = currentLeafOrder(pqt, true)
    (perm[1:end-1], nothing)
end

# The number of permutations is only known through orders(pqt), so collect() must not ask for length
Base.IteratorSize(::Type{<:PQTree}) = Base.SizeUnknown()
Base.eltype(::Type{<:PQTree}) = Vector{Int32}
