// Normalized time, firing rates and inputs. Independent of the UI.
const F=x=>1/(1+Math.exp(-8*x))
function drift([w,s],a=0){return [F(.5-s)-w,F(.5-w+a)-s]}
function advance(p,a,h){
 const shift=(v,t)=>[p[0]+t*v[0],p[1]+t*v[1]]
 const k=drift(p,a),l=drift(shift(k,h/2),a),m=drift(shift(l,h/2),a),n=drift(shift(m,h),a)
 return p.map((v,i)=>v+h*(k[i]+2*l[i]+2*m[i]+n[i])/6)
}
let start=[1,0]
for(let i=0;i<500;i++)start=advance(start,0,.05)
function threshold(a,h=.01){
 let p=start
 for(let i=1;i<=Math.round(4/h);i++){
 p=advance(p,a,h)
 if(p[1]>p[0])return i*h
 }
 return Infinity
}
function run(a,d,h=.01){
 let path=[start],end=Math.round(d/h)
 for(let i=0;i<end+Math.round(10/h);i++)path.push(advance(path[i],i<end?a:0,h))
 return {path,end,flips:path[end][1]>path[end][0]}
}
