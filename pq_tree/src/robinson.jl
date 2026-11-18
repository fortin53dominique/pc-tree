"""
"""
function mat2PQ(M::Matrix,diagonal::Bool=true)
	 m,n=size(M)
	 value2columns=Dict{eltype(M),Vector{Int}}[]
	 pqts=Union{Missing,PQTree}[]
	 if !diagonal
	    error("todo Robinson Pencil")
	 else
	    issymmetric(M)||error("not symmetric")
	    z=zero(eltype(M))
	    for i=1:m #consecutive columns
		val2col=Dict{eltype(M),Vector{Int}}()
	    	for j=1:n
		    if ismissing(M[i,j]) continue
		    elseif cmp(z,M[i,j])<0
		       V=get!(val2col,M[i,j],Int[])
		       push!(V,j)
		    end
		end
		push!(value2columns,val2col)
	    end
	    for v2c in value2columns
	    	pqt=missing
	    	for (k,v) in v2c
		    if length(v)<=1 continue end
		    if ismissing(pqt) pqt=PQTree(n) end # trivial on columns
		    #println(isTrivial(pqt) ? "trivial" : "")
		    !makeConsecutive(pqt,vec32(v)) && error("on same value "*string(k))
		end
		push!(pqts,pqt)
	    end
	    inters=PQTree[] 
	    success=Bool[]
	    trivialmap=vec32(Int[])
	    prev=PQTree(n)
	    for (i,pqt)  in enumerate(pqts) # PQTree[])
		if (ismissing(pqt) ||isTrivial(pqt)) #nothing to do 
		   push!(success,true)
		else
		   cp1=copy(prev,true); # keep ids
		   #println(indexRooted(cp1))
		   println(i,"-th PQtree\n",indexRooted(pqt)," valid")
		   suc=intersect(prev,pqt,trivialmap,trivialmap)
		   println("intersection",suc ? "done" : "fails")
		   push!(success,suc)
		   if success[end]
		      prev=cp1
		      println(indexRooted(cp1))
		      println("valid intersection")
		   else
		      println("intersection failure")
		      push!(inters,prev) #save valid intersection
		      prev=PQTree(n) # restart intersection with next PQTree
		   end
		end
		println(i,"==========\n",indexRooted(pqt)," intersection done")
	    end
	    if !isTrivial(prev) #last valid intersection 
	       push!(inters,prev)
	       println("inters ",length(inters),checkValid(prev))
	    end
	    println("=========on the fly intersections========")
	    for pqt in pqts
	    	println(indexRooted(pqt),checkValid(pqt))
	    end
	    println(success)
	    println("=========")
	    value2columns,pqts,inters,success
	end
end	    