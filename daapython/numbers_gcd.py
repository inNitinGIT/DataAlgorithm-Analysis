#Here gcd  of two number [optimisations]



def gcd(m,n):
    fm =[]
    fn=[]
    for i in range(1,m+1):
        if m%i==0:
            fm.append(i)
    
    for j in range(1,n+1):
        if n%j==0:
            fn.append(j)
        
    cn=[] # This stores the common divisors of m and n
    for i in range(1,min(m+1,n+1)):
        if m%i==0 or n%i==0 : 
            cn.append(i)

    return cn[-1]



gcd_number = gcd(8,88)
print(f"gcd of two numbers 8 and 88 is : {gcd_number}") 


#Now we will optimize the overall code by first removing the list form it: 





