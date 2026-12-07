# Basics of System Design 

## 1. Estimating with Back of The Envelope technique 

For example, we would want to design and estimate requests and storage capacity for twitter, how do we come with the right assumption?

We can do it in this fashion basically

Start with insights, in interview withAssumption : 
- MAU = 300 Million 
- Narrow down to 50% uses daily, so the DAU is 150 Million 

Out of those 150 Million, not all `tweets` 

### Analyzing Traffic (useful to estimate Read Writes, and other ops)
Lets, assume only 25% of them is tweeting actively 
And on average, each of them makes 2 Tweets

So our important numbers now are : 

- 150 M Daily Active Users
- 25% Actively Tweets
- 2 tweets / user

Current Insight can be translated as : 
2 * 0.25 * 150 = 0.5 tweets per DAU 

### Scaling Factor
Scaling factor is basically the `peak` traffic against its average, lets say, we get the information that the peak traffic is `2x`
so the scaling factor becomes 2x 


### Tweets / Rough Request Per Second 

Based on all that numbers we already get above, how can we estimate the numbers of RPS or in this case, tweet per second?

We can do this first :

```
150M DAU * 0.5 tweets / DAU * 2 Scale Factor / 86400 (seconds per day)
```

### The `back of the envelope` real means

To simplify this, the `back of the envelope` technique simply means to make all this numbers in the scale of tenth, and make it not targeting `accurate`, but kinda `acceptable accurate` number 

For example : 
- 150 Million becomes : 1.5 * 10^8
- 86400 seconds per day, we simplify this to 100k, which became 10^5

so the equation above we can do like 

```
1.5 * 10^8 * 0.5 * 2 / 10^5
```

As this is already simple lets just separate them by doing 

```
1.5 * 0.5 * 2 -> 1.5 
```

and 

```
10^8 / 10^5 -> 10^3 
```

which means its now 
```
1.5 * 10^3 -> 1500
```

Which means, basically we will aim to design for 1500 tweets / second
