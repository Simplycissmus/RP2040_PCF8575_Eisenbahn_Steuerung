# Odd-mode 2D electrostatic model. All distances micrometres.
import numpy as np
from scipy.sparse import diags,kronsum
from scipy.sparse.linalg import spsolve
def z(w, pitch=500, step=5, er=4.2):
 h=round(108.8/step);t=round(15.2/step);top=h+t+round(550/step)
 n=round(1400/step)-1;m=top-1
 def lap(n):return diags([-1.,2.,-1.],[-1,0,1],shape=(n,n))
 mat=kronsum(lap(n),lap(m),format='csr')
 y,x=np.mgrid[1:top,1:n+1]
 v=((abs(x*step-pitch/2)<=w/2)&(y>=h)&(y<=h+t)).astype(float).ravel()
 free=np.where(v==0)[0]
 v[free]=spsolve(mat[free,:][:,free],-(mat@v)[free])
 return 2*376.73/(er**.5*(v@(mat@v)))
# The symmetry plane of an odd mode is at zero potential. For 1 V,
# the discrete gradient energy gives C_odd / (epsilon_0 * epsilon_r).
# For homogeneous TEM, Zdiff = 2 / (v * C_odd).
if __name__ == '__main__':
    for width, dk in [(160, 4.2), (150, 4.0), (170, 4.5)]:
        print(f'{width} um, Dk {dk:.1f}, model {z(width, step=2.5, er=dk):.2f} ohm')
