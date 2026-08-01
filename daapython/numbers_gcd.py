#Here gcd  of two number [optimisations]


def gcd(m,n):
    minimum_val = min(m,n)
    while minimum_val>0:
        if m%minimum_val==0 and n%minimum_val==0:
            return minimum_val
        minimum_val=minimum_val-1
        




ans = gcd(47,20)
print(f"Gcd of 47 and 20 is: {ans}")

        


#Now we will optimize the overall code by first removing the list form it: 





