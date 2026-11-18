__precompile__(false) #could not be precompiled see __init__() comment

module pq_tree

    using Libdl 
    # function __init__() # would load libpctree too late since libPQTree has to be loaded after libPCTree
    if !isdefined(pq_tree,:hdlpctree)
       @warn("load PCTree lib")
        libpctree=find_library(["libPCTree"],[ENV["PCTree"]*"/build-debug"])
   	isempty(libpctree) && error("no library PCtree")
	hdlpctree=dlopen(libpctree,RTLD_GLOBAL) # RTLD_GLOBAL mandatory for undefined references in module PQTree
	@warn("loaded PCTree lib",hdlpctree)
    end
    using CxxWrap
    libpq()=joinpath(ENV["PQTree"],"libPQTree.so")
    defmod= "define_julia_module_pqtree"
    println(libpq, " ", defmod)
    import Base: copy, intersect, mark #before loading libpq
    @wrapmodule libpq defmod
    println(typeof(CxxWrap.CxxPtr{PQTree}))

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
