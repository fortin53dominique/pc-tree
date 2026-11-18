module pq_tree

    using CxxWrap
    using Libdl

    """
    Path of the CxxWrap library libPQTree built by pq_tree/CMakeLists.txt.
    The library of the build directory pq_tree/build, next to these sources, is
    used when it exists, so that a stale environment variable cannot load
    another build; otherwise the one in the directory given by the
    environment variable PQTree. It is looked up at precompilation and at
    each loading of the module.
    """
    function libpq()
        name = "libPQTree." * Libdl.dlext
        lib = normpath(joinpath(@__DIR__, "..", "build", name))
        isfile(lib) && return lib
        if haskey(ENV, "PQTree")
            lib = joinpath(ENV["PQTree"], name)
            isfile(lib) && return lib
        end
        error("libPQTree not found in pq_tree/build" * (haskey(ENV, "PQTree") ? " nor in ENV[\"PQTree\"] = $(ENV["PQTree"])" : "") *
              ": build it with CMake (see README)")
    end
    const defmod = "define_julia_module_pqtree"
    import Base: copy, intersect, mark #before loading libpq
    @wrapmodule(libpq, defmod)
    __init__() = @initcxx

    const FLOAT_PRECISION=1.e-1
    import Base: cmp, iterate, inv
    vec32=a::Vector->StdVector{Int32}(a)  
    import Base: cmp, inv
    cmp(f1::Missing,f2::Missing)=0
    #careful sign(f1-f2) wrt typemin(typeof(f1)) => f1<f2 instead of sign(f1-f2)
    cmp(f1::Union{Missing,Float64},f2::Union{Missing,Float64})=ismissing(f1)&&ismissing(f2) ? 0 : ismissing(f1) ? +1 : ismissing(f2) ? -1 : abs(f1-f2)<=FLOAT_PRECISION ? 0 : f1<f2 ? -1 : +1
    cmp(f1::Union{Missing,Int},f2::Union{Missing,Int})=ismissing(f1)&&ismissing(f2) ? 0 : ismissing(f1) ? +1 : ismissing(f2) ? -1 : f1==f2 ? 0 : f1<f2 ? -1 : +1
    inv(perm::Vector{Int})=(perminv=zeros(Int,length(perm));[perminv[perm[i]]=i for i=1:length(perm)];perminv)

    export cmp, inv, vec32

    include("pq_tree_iterate.jl")
    include("pq_tree_queries.jl")
    export orders_big, isadmitted, restrictions, sametree, issubtree
    export canonicalID, pnodeChildCounts, admits, setVerbose
    export PQTree, checkValid, isTrivial, makeConsecutive, getRestrictions, intersect
    export copy, indexLeaf, LeafCount, PNodeCount, CNodeCount
    export mark, indices, orders, isCircularOrder # all leaves of PCTree
     export cmp, inv
    export indexRooted, iterate # permutations of PQTree (mark in PCTree excluded)
    #export firstEmbedding, nextEmbedding, currentLeafOrder //only for Julia iterator (do not export)

    import LinearAlgebra: issymmetric
    issymmetric(M::Matrix)= mapreduce(v->(ismissing(v)||iszero(v)),&,M-M')

    export issymmetric

    include("dissimilarity.jl")
    export ij2ind,lower2ij,upper2ij,isRobinson,pivots,strictTriple

end # module pq_tree
