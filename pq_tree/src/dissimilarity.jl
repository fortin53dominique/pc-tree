using Combinatorics
"""
Check non negative matrix for Robinson property
"""
function isRobinson(M::Matrix,diagonal::Bool=true)
	 m,n=size(M)
	 if diagonal
	    issymmetric(M)||error("not symmetric")
	    for i=1:m #monotonicity columwise
	    	val=zero(eltype(M))
	    	for j=i+1:n-1
		    if ismissing(M[i,j]) continue
		    else
		       c=cmp(val,M[i,j])
		       if c>0 return false
		       elseif c<0
		          val=M[i,j]
		       end
		    end
		end
            end
	    for j=1:n #monotonicity rowwise
	    	val=zero(eltype(M))
	    	for i=j-1:-1:1
		    if ismissing(M[i,j])  continue 
		    else
		       c=cmp(val,M[i,j])
		       if c>0 return false
		       elseif c<0
		          val=M[i,j]
		       end
		    end
		end
             end
	 else # non diagonal
	    for i=1:m #monotonicity columwise
	    	val=zero(eltype(M))
	    	for j=1:n
		    if ismissing(M[i,j])  continue 
		    else
		       c=cmp(val,M[i,j])
		       if c>0 return false
		       elseif c<0
		          val=M[i,j]
		       end
		    end
		end
            end
	    for j=1:n #monotonicity rowwise
	    	val=zero(eltype(M))
	    	for i=m:-1:1
		    if ismissing(M[i,j])  continue 
		    else
		       c=cmp(val,M[i,j])
		       if c>0 return false
		       elseif c<0
		          val=M[i,j]
		       end
		    end
		end
             end
	 end
	 true
end
"""
vec triangular indexing to index of matrix entry typ -1 => lower triangular 0 => strict  1 = upper triangular
"""
function ij2ind(i::Int,j::Int,n::Int,typ::Int=0)
	 errstr="indexing"*string((i,j))
	 (i<=0 || i>n || j<=0 || j>n)  && error(errstr)
	 typ==0 && i==j && error("strict triangular "*errstr)
	 typ<0 && i<j && error("lower triangular "*errstr)
	 typ>0 && i>j && error("upper triangular "*errstr)
	 s=div(j*(j-1),2)
	 typ==0 ? (i<j ? s+1 : n*(j-1)-s)+i-j :
	 typ>0 ? s+i : (n+1)*(j-1)-s+i-j+1
end	 


"""
generic indexing from implicit basis index to lower triangular [i,j] column major i >= j
"""
function lower2ij(ind::Int,n::Int,isstrict::Bool=true)
	 if isstrict # strict lower triangular [row,column]
	    dim=div(n*(n-1),2)
	    ind<=0 || ind>dim ? (println((ind,dim,n));error("bad index")) :
	    (c=ceil(Int,((2n-1-sqrt((2n-1)^2-8ind))/2)); [c+ind-div((c-1)*(2n-c),2),c])
	 else # diagonal included lower triangular [row,column]
	    dim=div(n*(n+1),2)
	    ind<=0 || ind>dim ? (println((i,dim,n));error("bad index")) :
	    (c=ceil(Int,((2n+1-sqrt((2n+1)^2-8ind))/2)); [c-1+ind-div((c-1)*(2n+2-c),2),c])
	 end
end	 
"""
generic indexing from implicit basis index to matrix representation in upper triangular [i,j] column major i  <= j
"""
function upper2ij(ind::Int,n::Int,isstrict::Bool=true)
	 if isstrict # strict upper triangular [row,column] 1<=row<column
	    dim=div(n*(n-1),2)
	    ind<=0 || ind>dim ? (println((ind,dim,n));error("bad index")) :
	    (c=floor(Int,((3+sqrt(9+8(ind-2)))/2)); [ind-div((c-1)*(c-2),2),c])
	 else # diagonal included lower triangular [row,column] 1<=row<=column
	    dim=div(n*(n+1),2)
	    ind<=0 || ind>dim ? (println((i,dim,n));error("bad index")) :
	    (c=floor(Int,(1+sqrt(1+8(ind-1)))/2); [ind-div(c*(c-1),2),c])
	 end
end	 


"""
Stats rows w.r.t. min/max value, columns indices, #entries != min/max value o(n²)
"""
function pivots(M::Matrix,rows::Vector{Int}=collect(1:size(M,1)),cols::Vector{Int}=collect(1:size(M,2));maxi::Bool=true)
	 #rowwise or columnwise to do
	 !issymmetric(M[rows,cols])&&error("not symmetric")
	 m,n=length(rows),length(cols)
	 z=zero(eltype(M))
	 row2ext=fill((maxi ? typemin(z) : typemax(z)),m)
	 row2cnt=fill(Int[],m) 
	 for (i,r) in enumerate(rows)
	     for (j,c) in enumerate(cols)
	     	 if r==c || ismissing(M[r,c]) continue end #diagonal
		 sense=cmp(M[r,c],row2ext[i])
		 if sense==0
		    push!(row2cnt[i],j)
		 elseif xor(maxi,sense<0) #new extremum
		    row2ext[i]=M[r,c]
		    other=length(row2cnt[i])
		    cnt= other==0 ? 0 : row2cnt[i][1]+other-1
		    row2cnt[i]=Int[cnt,j]
		 else
		    row2cnt[i][1]+=1 # count != extrema 	
		 end
	     end
	 end
	 row2ext,row2cnt
end

function ltExtCnt(t1::Tuple{Number,Vector{Int}},t2::Tuple{Number,Vector{Int}})
	 c=cmp(t1[1],t2[1])
	 if c<0 return true
	 elseif c>0 return false
	 end
	 c=cmp(t1[2][1],t2[2][1])
	 if c<0 return true
	 elseif c>0 return false
	 end
	 cmp(t1[2][2:end],t2[2][2:end])<0
end
"""
find strict triple t such that M[t,t] is Robinson (a single permutation of t is Robinson) 
"""
function strictTriple(M::Matrix,rows::Vector{Int}=collect(1:size(M,1)))
	 !issymmetric(M[rows,rows])&&error("not symmetric")
	 m=length(rows)
	 z=zero(eltype(M))
	 edges=fill(Int[],m)
	 perm=[p for p in permutations(collect(1:3))]
	 for (i,r) in enumerate(rows)
	     for (j,c) in enumerate(rows)
	     	 if r==c || ismissing(M[r,c]) continue end #diagonal or missing
		 for (k,u) in enumerate(rows)
		     if u==r || u==c || ismissing(M[r,u]) || ismissing(M[c,u]) continue end
		     rob=Bool[]
		     q=[r,c,u]
		     for p in perm
		     	 indx=q[p]
			 tst=isRobinson(M[q,q])
			 push!(rob,tst)
		     end
		     xperm=findall(rob)
		     if length(xperm)==1 #single permutation
		     	v=[i,j,k][perm[xperm[1]]]
			push!(edges[v[1]],v[2])
			push!(edges[v[1]],v[3])
			push!(edges[v[2]],v[3])
		     end
		 end
	     end
	 end
	 edges
end	 
