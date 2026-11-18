const FLOAT_PRECISION=1.e-1

import Base: cmp, getindex, size, indexin
cmp(f1::Missing,f2::Missing)=0
#careful sign(f1-f2) wrt typemin(typeof(f1)) => f1<f2 instead of sign(f1-f2)
cmp(f1::Union{Missing,Float64},f2::Union{Missing,Float64})=ismissing(f1)&&ismissing(f2) ? 0 : ismissing(f1) ? +1 : ismissing(f2) ? -1 : abs(f1-f2)<=FLOAT_PRECISION ? 0 : f1<f2 ? -1 : +1
cmp(f1::Union{Missing,Int},f2::Union{Missing,Int})=ismissing(f1)&&ismissing(f2) ? 0 : ismissing(f1) ? +1 : ismissing(f2) ? -1 : f1==f2 ? 0 : f1<f2 ? -1 : +1

Dindex=Union{Int,Colon,UnitRange{Int},StepRange{Int,Int},Vector{Int}}
getindex(D::Dissimilarity,i::Dindex,j::Dindex)=getindex(D.M,i,j)

size(D::Dissimilarity,dim::Int)=size(D.M,dim)

import LinearAlgebra: issymmetric, inv

issymmetric(M::Matrix)= mapreduce(v->(ismissing(v)||iszero(v)),&,M-M')
issymmetric(D::Dissimilarity)= issymmetric(D.M)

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
	 else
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
strict triangular indexing to index of representative
"""
ij2ind(i::Int,j::Int,D::Dissimilarity,typ::Int=0)=ij2ind(i,j,size(D,1),typ)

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
find rows with maximum number of maximum non negative values in M o(n^2)
"""
function pivots(M::Matrix,rows::Vector{Int}=collect(1:size(M,1)),cols::Vector{Int}=collect(1:size(M,2));maxi::Bool=true)
	 #rowwise or columnwise to do
	 !issymmetric(M)&&error("not symmetric")
	 m,n=length(rows),length(cols)
	 z=zero(eltype(M))
	 row2ext=fill((maxi ? typemin(z) : typemax(z)),m)
	 row2cnt=zeros(Int,m,2)
	 for (i,r) in enumerate(rows)
	     for (j,c) in enumerate(cols)
	     	 if r==c continue end #diagonal
		 if ismissing(M[r,c]) row2cnt[i,2]+=1 #missing
		 else
		    sense=cmp(M[r,c],row2ext[i])
		    if sense==0
		       row2cnt[i,1]+=1
		    elseif xor(maxi,sense<0) #new extremum
		       row2ext[i]=M[r,c]
		       row2cnt[i,1]=1
		    end
		 end
	     end
	 end
	 row2ext,row2cnt
end

recursiveRefine(M::Matrix,p::Int,In::DLL,S::Vector{DLL},Out::DLL)=recursiveRefine(M,p,In,(isempty(S) ? Int[] : reduce(append!,S)),Out)

function recursiveRefine(M::Matrix,p::Int=0,In::DLL=Int[],S::DLL=Int[],Out::DLL=Int[])
	 if iszero(p) #init
	    p,incrdict=distances(M)
	    incrS=collect(values(incrdict))
	    d=zero(eltype(M))
	 elseif isempty(S) || (isempty(In) && isempty(Out)) return(S)
	 elseif isempty(In)
	     d=M[p,Out[end]]
	     println([p,Out[end]],"refine out ",S)
	     q,incrdict=refine(M,Out[end],S)
	     resize!(Out,length(Out)-1)
	     revS=DLL[]
	     incrS=DLL[]
	     for (val,lst) in incrdict
	     	 if val>d
		    incrS=push!(incrS,lst)
		 else
		    revS=push!(revS,lst)
		 end
	     end
	     if !isempty(revS)
	     	incrS=append!(reverse(revS),incrS)
	     end
	 else
	     d=M[p,In[end]]
	     println([p,In[end]],"refine in ",S)
	     q,incrdict=refine(M,In[end],S)
	     resize!(In,length(In)-1)
	     incrS=collect(values(incrdict))
	  end
	  println(p,"distance:",d," In ",In," parts S ",incrS," Out ",Out)
	  T=DLL[]
	  for (i,Si) in enumerate(incrS)
	      if isempty(Si) continue end
	      if i>1
		 In=append!(reduce(append!,incrS[1:i-1]),In)
	      end
	      if i<length(incrS)
	      	 Out=append!(reduce(append!,incrS[i+1:end]),Out)
	      end
	      println(" part ",i," In ",In," S ",Si," Out ",Out)
	      res=recursiveRefine(M,p,In,Si,Out)
	      println("=>",res)
	      if !isempty(res)
	      	 push!(T,eltype(res)<:Int ? res : reduce(append!,res))
	      end
	  end
	  println(T)
	  T
end

"""
divide and conquer from pivots
refine M[rows,cols] => diagonal block if rows==cols else horizontal for left to diagonal block otherwise above diagonal block
"""
function refine(M::Matrix,rows::Vector{Int}=collect(1:size(M,1)),cols::Vector{Int}=collect(1:size(M,2)),horizontal::Bool=true)
	 if max(length(rows),length(cols))<=3
	    @warn(string(M[rows,cols])*"is Robinson")
	    return [(rows,cols,0,Int[])]
	 end
	 @warn(isequal(rows,cols),rows,cols)
	 piv=pivots(M,rows,cols)
	 if isempty(piv) return [] end
	 res=Tuple{Vector{Int},Vector{Int},Int,Vector{Int}}[]
	 if length(piv)==1
	    res=[(rows,cols,piv[1]...)]
	 elseif isequal(rows,cols) #diagonal block
	    rowset=Set(map(rc->rc[1],piv))
	    colset=unique(map(rc->Set(rc[2]),piv))
	    rowsdiffcols=map(c->setdiff(rowset,c),colset)
	    if length(rowsdiffcols)==1
	       push!(rowsdiffcols,colset[1])
	    elseif length(rowsdiffcols)==2
	       inter=setdiff(Set(rows),union(rowsdiffcols...))
	       !isempty(inter)&&push!(rowsdiffcols,inter)
	    else error("split"*string(rowsdiffcols))
	    end
	    for block in rowsdiffcols #diagonal block
	       	indx=collect(block)
		fin=refine(M,indx,indx)
	       	@warn(block,M[indx,indx],fin)
		append!(res,fin)
	    end
	 elseif isempty(intersect(rows,cols)) #offdiagonal block above main diagonal
	    @warn(M[rows,cols],piv)
	    rowset=Set(map(rc->rc[1],piv))
	    colset=unique(map(rc->Set(rc[2]),piv))
	    #todo shrinking
	    if horizontal && length(colset)==1 && length(rowset)==length(rows) #shrink from the right
	       res=refine(M,rows,collect(setdiff(cols,colset[1])),horizontal)
	    end
	    if !horizontal && length(colset)==1 && length(colset[1])==length(cols) #shrink from the top
	       res=refine(M,collect(setdiff(rows,rowset)),cols,horizontal)
	    end
	 else error("bad rectangular block")
	 end
	 res
end
"""
increasing outgoing distances from p
"""
function refine(M::Matrix,p::Int,S::DLL=collect(1:size(M,2)))
	 m,n=size(M)
	 !(1<=p && p<=m) && error("bad arguments")
	 dist2dll=SortedDict{eltype(M),Vector{Int}}()
	 for c in S
	     !(1<=c && c<=n) && error("bad outgoing indexing")
       	     if c==p || ismissing(M[p,c]) continue end
	     V=get!(dist2dll,M[p,c],Int[]) 
	     push!(V,c)
	 end
	 p,dist2dll
end

"""
increasing distances M[p,:] where p is selected by maximum outgoing distance, maximum occurences , minimum missing entries
"""
function distances(M::Matrix)
	 m,n=size(M)
	 m!=n && error("not square")
	 p=(0,Int[])
	 # maximal not missing outgoing arcs from vertex
	 distlgthdefs=(M[1,1],0,0)
	 for i=1:n
	     farthest=M[i,i]
	     outgoing=Int[]
	     ndefs=0
	     for j=1:n
	     	 if j==i || ismissing(M[i,j])continue end
		 ndefs+=1
		 if cmp(M[i,j],farthest)>0
		    resize!(outgoing,0)
		    farthest=M[i,j]
		 end
		 cmp(M[i,j],farthest)>=0 && push!(outgoing,j)
	     end
	     dld=(farthest,length(outgoing),ndefs)
	     if cmp(dld,distlgthdefs)>0
	     	distlgthdefs=dld
		p=(i,outgoing)
	     end
	 end
	 refine(M,p[1])
end
"""
Checking Robinson inversions along rows and columns \\Theta(n^2)
"""
function inversions(M::Matrix)
	 m,n=size(M)
	 m!=n && error("not square")
	 outgoing=Matrix{Union{Missing,Int}}(fill(missing,n,n))
	 for i=1:n
	     outgoing[i,i]=0
	     # remind current rightmost maximum (index,value)
	     outmax=(i,M[i,i]) 
	     for j=i-1:-1:1
	     	 if ismissing(M[i,j]) continue end
		 tstprv=!ismissing(M[i,j+1]) && cmp(M[i,j],M[i,j+1])<0
		 tstmax=cmp(M[i,j],outmax[2])
		 outgoing[i,j]=tstprv ? j+1 : tstmax<0 ? outmax[1] : 0
		 if tstmax>=0 outmax=(j,M[i,j]) end #rightmost current maximum
	     end
	     # remind current leftmost maximum (index,value)
	     outmax=(i,M[i,i]) 
	     for j=i+1:n
	     	 if ismissing(M[i,j]) continue end
		 tstprv=!ismissing(M[i,j-1])&& cmp(M[i,j],M[i,j-1])<0
		 tstmax=cmp(M[i,j],outmax[2])
		 outgoing[i,j]=tstprv ? j-1 : tstmax<0 ? outmax[1] : 0
		 if tstmax>=0 outmax=(j,M[i,j]) end #leftmost current maximum
	     end
	 end
	 ingoing=Matrix{Union{Missing,Int}}(fill(missing,n,n))
	 for i=1:n
	     ingoing[i,i]=0
	     # remind current bottommost (index,value)
	     inmax=(i,M[i,i]) 
	     for j=i-1:-1:1
	     	 if ismissing(M[j,i]) continue end
		 tstprv=!ismissing(M[j+1,i])&& cmp(M[j,i],M[j+1,i])<0
		 tstmax=cmp(M[j,i],inmax[2])
		 ingoing[j,i]=tstprv ? j+1 : tstmax<0 ? inmax[1] : 0
		 if tstmax>=0 inmax=(j,M[j,i]) end #bottommost current maximum
	     end
	     # remind current topmost (index,value)
	     inmax=(i,M[i,i]) 
	     for j=i+1:n
	     	 if ismissing(M[j,i]) continue end
		 tstprv=!ismissing(M[j-1,i])&& cmp(M[j,i],M[j-1,i])<0
		 tstmax=cmp(M[j,i],inmax[2])
		 ingoing[j,i]=tstprv ? j-1 : tstmax<0 ? inmax[1] : 0
		 if tstmax>=0 inmax=(j,M[j,i]) end #topmost current maximum
	     end
	 end
	 outgoing,ingoing
end

function violated(M::Matrix)
	 m,n=size(M)
	 m!=n && error("not square")
	 #outgoing
	 violatedrows=Vector{Int}[]
	 for i=1:n
	     viol=Int[]
	     for k=i+2:n
	     	 if ismissing(M[i,k]) continue end
		 valik=M[i,k]
		 for j=i+1:k-1
	     	     if ismissing(M[i,j])|| ismissing(M[j,k]) continue end
		     valm=cmp(M[i,j],M[j,k])>=0 ? M[i,j] : M[j,k]
		     if cmp(valik,valm)<0
		     	push!(viol,k)
			break
		     end
		 end
	     end
	     push!(violatedrows,viol)
	 end
	 #ingoing
	 violatedcols=Vector{Int}[]
	 for i=1:n
	     viol=Int[]
	     for k=i+2:n
	     	 if ismissing(M[k,i]) continue end
		 valki=M[k,i]
		 for j=i+1:k-1
	     	     if ismissing(M[j,i])|| ismissing(M[k,j]) continue end
		     valm=cmp(M[j,i],M[k,j])>=0 ? M[j,i] : M[k,j]
		     if cmp(valki,valm)<0
		     	push!(viol,k)
			break
		     end
		 end
	     end
	     push!(violatedcols,viol)
	 end
	 violatedrows,violatedcols
end	 

"""
violated Robinson inequalities to Rooted circuits along with correspondence vertex to adjacent edges

"""
function violated(D::Dissimilarity)
	 n=size(D,1)
	 #rooted circuits
	 frst=findfirst(!ismissing,D.M)
	 frst==nothing && error("all missing")	 
	 Slack=typeof(D[frst[1],frst[2]])
	 RootedCircuit=ROOTED_CIRCUIT==2 ? Tuple{Int,Int,Slack} : Tuple{Int,Int,Int,Slack}
	 edges=RootedCircuit[]
	 vtx2rc=Dict{Int,Set{Int}}()
	 for i=1:n-2
	     for j=i+1:n-1
	     	 if ismissing(D[i,j]) continue end
	     	 for k=j+1:n
	     	     if ismissing(D[i,k]) continue end
		     ik=ij2ind(i,k,n)
		     if ROOTED_CIRCUIT==2
		     	if !ismissing(D[i,j]) && D[i,k]<D[i,j] #rowwise rooted circuit 
		     	   ij=ij2ind(i,j,n)
			   push!(edges,(ik,ij,D[i,j]-D[i,k])) #rooted circuit with slack
			   edge=size(edges)
			   for vtx in [ik,ij]
			       rc=get!(vtx2rc,vtx,Set{Int}())
			       union!(rc,edge)
			   end
		        end
		     	if !ismissing(D[j,k]) && D[i,k]<D[j,k] # columnwise rooted circuit 
		     	   jk=ij2ind(j,k,n)
			   push!(edges,(ik,jk,D[j,k]-D[i,k])) #rooted circuit with slack
			   edge=size(edges)
			   for vtx in [ik,jk]
			       rc=get!(vtx2rc,vtx,Set{Int}())
			       union!(rc,edge)
			   end
		        end
		     else # all 3 defined only
			if ismissing(D[j,k]) continue end
		     	if D[i,k]<max(D[i,j],D[j,k]) #rooted circuit 
		     	   ij=ij2ind(i,j,n)
		     	   jk=ij2ind(j,k,n)
			   push!(edges,(ik,ij,jk,max(D[i,j],D[j,k])-D[i,k])) #rooted circuit with slack
			   edge=size(edges)
			   for vtx in [ik,ij,jk]
			       rc=get!(vtx2rc,vtx,Set{Int}())
			       union!(rc,edge)
			   end
			end
		     end
		 end
	     end
	 end
	 #extreme points are vertices which are not a root
	 edges,vtx2rc
end

extreme(edges::Vector{Tuple},D::Dissimilarity)=(n=size(D,1);setdiff(collect(1:div(n*(n-1),2)),map(edge->edge[1],edges)))

sequence(D::Dissimilarity)=sequence(D.M,violated(D)...)
"""
antimatroid sequence
"""
function sequence(M::Matrix,edges::Vector{<:Tuple},vtx2rc::Dict{Int,Set{Int}};target::Vector{Int})
	 n=size(M,1)
	 maxviol=Int[]
	 lgthviol=0
	 for (vtx,rc) in vtx2rc
	     nviol=0
	     for e in rc
	     	 if vtx==edges[e][1] nviol+=1 end #root
	     end
	     cp=cmp(lgthviol,nviol)
	     if cp<0
	     	resize!(maxviol,0)
		lgthviol=nviol
	     end
	     if cp<=0 push!(maxviol,vtx) end
	 end
	 @warn("max violated",lgthviol,maxviol)
	 interviol=intersect(target,maxviol)
	 for vtx in maxviol
	     @warn(upper2ij(vtx,n))
	 end
	 @warn(interviol)
	 for vtx in interviol
	     @warn(upper2ij(vtx,n))
	 end
	 
	 Slack=typeof(edges[1][end])
	 minvtx=Int[]
	 minprio=(typemax(Int),typemax(Slack)) # (circuit degree, -violation)
	 for (vtx,rc) in vtx2rc
	     d=length(rc)
	     r=0
	     viol=typemax(Slack)
	     for e in rc
	     	 if vtx==edges[e][1] r+=1 end #root
		 viol=min(viol,edges[e][end])
	     end
	     prio=(d-r,viol)
	     cp=cmp(prio,minprio)
	     if cp<0
	     	resize!(minvtx,0)
		minprio=prio
	     end
	     if cp<=0 push!(minvtx,vtx) end
	 end
	 @warn("min(circuit degree, -violation)",minprio)
	 intermin=intersect(target,minvtx)
	 @warn(minvtx,intermin)
	 for vtx in intermin
	     @warn(upper2ij(vtx,n))
	 end
	 irng=[n,0]
	 jrng=[n,0]
	 for vtx in minvtx
	     i,j=upper2ij(vtx,n)
	     irng=[min(irng[1],i),max(irng[2],i)]
	     jrng=[min(jrng[1],j),max(jrng[2],j)]
	 end
	 @warn(irng,jrng)
	 maxvtx=Int[]
	 maxprio=(typemax(Int),typemax(Slack)) # (circuit degree, violation)
	 for (vtx,rc) in vtx2rc
	     d=length(rc)
	     r=0
	     viol=typemax(Slack)
	     for e in rc
	     	 if vtx==edges[e][1] r+=1 end #root
		 viol=min(viol,-edges[e][end])
	     end
	     prio=(r,viol)
	     cp=cmp(prio,maxprio)
	     if cp<0
	     	resize!(maxvtx,0)
		maxprio=prio
	     end
	     if cp<=0 push!(maxvtx,vtx) end
	 end
	 @warn("min(root degree, violation)",maxprio)
	 intermax=intersect(target,maxvtx)
	 @warn(maxvtx,intermax)
	 for vtx in intermax
	     @warn(upper2ij(vtx,n))
	 end
	 irng=[n,0]
	 jrng=[n,0]
	 for vtx in maxvtx
	     i,j=upper2ij(vtx,n)
	     irng=[min(irng[1],i),max(irng[2],i)]
	     jrng=[min(jrng[1],j),max(jrng[2],j)]
	 end
	 @warn(irng,jrng)
	 error("todo")
	pq=PriorityQueue(zip(minvtx,fill(minprio,length(minvtx))))
	@warn(minprio,pq)
	while !isempty(pq)
	      vtx=dequeue!(pq)
	      @warn(vtx,deg[vtx,1])
	      if iszero(deg[vtx,1]) continue end #already processed
	      #remove incident edges
	      updatepq=Tuple{Int,Int}[]
	      for edge in get(vtx2rc,vtx,[])
	      	  root=edges[edge][1]
	      	  @warn(vtx,edges[edge])
		  inc=get(vtx2rc,root,[])
		  setdiff(inc,edge)
		  deg[root,1]-=1
		  for circ in edges[edge][2:ROOTED_CIRCUIT]
		      inc=get(vtx2rc,circ,[])
		      setdiff(inc,edge)
		      deg[circ,2]-=1
		      if iszero(deg[circ,2]) push!(updatepq,(circ,deg[circ,1])) end
		  end
	      end
	      for (circ,d) in updatepq
	      	  if d!=deg[circ,1] @warn((d,deg[circ,1])) end 
	      	  enqueue!(pq,circ,deg[circ,1])
	      end
	      push!(seq,vtx)
	      deg[vtx,1]=0 #remove vtx
	end
	seq
end

"""
check rooted circuits vs sequence
"""
indexin(edges::Vector{Tuple},seq::Vector{Int})=map(edge->indexin(edge,seq),edges)


inv(perm::Vector{Int})=(perminv=zeros(Int,length(perm));[perminv[perm[i]]=i for i=1:length(perm)];perminv)

indexin(perm::Vector{Int},D::Dissimilarity)=indexin(perm,sequence(D))
"""
indexin permutation and its inverse in sequence (typ sets triangular indexing)
"""
function indexin(perm::Vector{Int},seq::Vector{Int},typ::Int)
	 n=length(perm)
	 toind=t->iszero(typ)&&t[1]==t[2] ? 0 : ij2ind(t...,n,typ)
	 println(map(toind,zip(collect(1:n),perm)))
	 println(map(toind,zip(collect(1:n),inv(perm))))
	 indx=Base.indexin(map(toind,zip(collect(1:n),perm)),seq)
	 invindx=Base.indexin(map(toind,zip(collect(1:n),inv(perm))),seq)
	 indx,invindx
end

"""
permanent structure of dissimilarity with missing entries
"""
function dissimilarity(M::Matrix)
	 p,dist=distances(M)
	 Dissimilarity(M,p,collect(values(dist)))
end


inversions(D::Dissimilarity)=inversions(D.M)



