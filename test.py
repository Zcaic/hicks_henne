from out.my_ext import hicks_henne
import numpy as np
import aerosandbox as asb
import matplotlib.pyplot as plt

af=asb.Airfoil("naca0012")

coords=af.coordinates 
upper_coords=af.upper_coordinates()
print(coords.shape)
lower_coords=af.lower_coordinates()

xk=np.array([0.0,0.5,1.0])
heights=np.array([0.03,0.06,0.01])

new_upper_coords=hicks_henne(upper_coords,xk,heights)
new_coords=np.vstack([new_upper_coords,lower_coords[1:]])
print(new_coords.shape)

fig=plt.figure()
ax=fig.add_subplot(111)
ax.plot(coords[:,0],coords[:,1],label="old")
ax.plot(new_coords[:,0],new_coords[:,1],label="new")
ax.legend()
plt.show()