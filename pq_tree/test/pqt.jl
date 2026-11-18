import Random: randcycle
# Load the pq_tree module: as a package when it is installed (Pkg.develop),
# otherwise from the source folder next to this file.
if Base.find_package("pq_tree") !== nothing
    using pq_tree
else
    include(joinpath(@__DIR__, "..", "src", "pq_tree.jl"))
    using .pq_tree
end
using CxxWrap

    pqt1=PQTree(9)
    vec32=a::Vector->StdVector{Int32}(a)
    collect32=a::Union{UnitRange{Int},StepRange{Int}}->vec32(collect(a))
    success=Bool[]
    push!(success,makeConsecutive(pqt1,collect32(1:3)))
    push!(success,makeConsecutive(pqt1,collect32(4:6)))
    push!(success,makeConsecutive(pqt1,collect32(1:2)))
    push!(success,makeConsecutive(pqt1,collect32(2:3)))
    push!(success,makeConsecutive(pqt1,collect32(1:4)))

    println("all success is ",reduce(&,success))
    cnt1=pq_tree.orders(pqt1)
    println("#Node counts",[Int(LeafCount(pqt1)),Int(PNodeCount(pqt1)),Int(CNodeCount(pqt1))],cnt1)
    indx1=pq_tree.indices(pqt1); 
    println("pqt1 indices ",indx1)
    perm1=indx1[randcycle(length(indx1))]
    println(perm1)
    valid=isCircularOrder(pqt1,vec32(perm1))
    println(perm1,(valid ? " " : " not ")*"valid")
    println("#permutations=",cnt1," vs ",factorial(LeafCount(pqt1)-1))
    for p in (cnt1<100 ? pqt1 : [])
    	println(p)
    end
    println("pqt1 indices",indx1);
    #    pqt1=nothing #force ~PQTree thru differed gc
    pqt2=PQTree("0:(14:[15:(6, 5), 4, 3, 2, 1], 10, 9, 8, 7)",3);
    indx2=pq_tree.indices(pqt2);
    cnt2=pq_tree.orders(pqt2)
    println("pqt2 indices",indx2);
    println("#Node counts",[Int(LeafCount(pqt2)),Int(PNodeCount(pqt2)),Int(CNodeCount(pqt2))],cnt2)
    perm2=collect(3:12)
    valid=isCircularOrder(pqt2,vec32(perm2))
    println(perm2,(valid ? " " : " not ")*"valid")
    println("#permutations=",cnt2," vs ",factorial(LeafCount(pqt2)-1))
    for p in (cnt2<100 ? pqt2 : [])
    	println(p)
    end
    
    println(indexRooted(pqt2))
    PQT2=copy(pqt2);
    println(indexRooted(PQT2))
    println("mapping pqt2 to pqt1")
    perm2=[3,4,5,6,7,8,9,10,11,12]
    perm1=[1,2,3,4,5,6,7,8,9,10]
    perm2=Int[]
    perm1=Int[]
    perm2=[7,9,10,12,9,7]
    perm1=[1,6,7,8,5,10]
    println(perm2')
    println(perm1')
    success=inter(pqt1,pqt2,vec32(perm2),vec32(perm1))
    cnt1=pq_tree.orders(pqt1)
    println("intersect ",success," cnt ",cnt1)
      for p in (cnt1<100 ? pqt1 : [])
    	println(p)
    end
    uniqueID(pqt1,Base.stdout)
    