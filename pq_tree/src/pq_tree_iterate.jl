"""
Generate all permutations of PQTree.
Because the number of permutation can be large, this function returns an iterator object.
"""
function iterate(pqt::PQTreeAllocated)
    firstEmbedding(pqt)
    perm=currentLeafOrder(pqt,true)
    nxt=true
    state=Pair(perm[1:end-1],nxt)
    Base.iterate(pqt,state)
end
function iterate(pqt::PQTreeAllocated,state::Pair)
    if state[2]
       perm=currentLeafOrder(pqt,true)
       nxt=nextEmbedding(pqt)
       nxtstate=Pair(perm[1:end-1],nxt)
       (state[1],nxtstate)   
    else nothing
    end
end
