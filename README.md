# Personne's Microkernel

The current state of the project can be seen in the [boot documentation](./docs/boot.md).

All repositary conventions are established in the [conventions specification](./docs/conventions.md).

## Rationale

It was over a year ago that, when I took pride in the fact that I was still holding out,
still able to, and actively writing code myself, without stupid LLM-based autocompletes in my
IDEs--since relying on those "tools" and expecting them to produce code that is not complete
garbage was foolish.

But then something happened: first slowly, when Claude in the web got good enough to pump out
decent code, and with enough steering and proper guidance even code in some aspects superior
to mine (maintainability). And when the floodgates opened, the inertia won't let you close them.

Since then, I have found myself relying more and more on those agents, and to be frank, it is
rationale. Why on earth would you write code by hand? It is so slow, so inefficient and even the
output is--from many perspectives--inferior to what an agent will produce faster, neater and
even better.

That's not to say that LLMs have reached a superhuman ability to write code, absolutely not, but
we must consider not just intelligence, but also speed and cost. And those "tools" have reached
a point where a slight sacrifice in intelligence is worth the other two categories, just look at
this graph, stolen from [https://artificialanalysis.ai/](https://artificialanalysis.ai/) satirically
adapted to include types of "humans".

<!-- Not many people will see this, but I am actually kind of starting to like Javascript, lambdas innit are super clean -->

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/rational/diagram/model-bars-dark.png">
  <source media="(prefers-color-scheme: light)" srcset="docs/rational/diagram/model-bars.png">
  <img alt="Model bars diagram" src="docs/rational/diagram/model-bars.png">
</picture>

I digress, the point is that LLMs are here now but I want to continue to write code. How do I force
my brain to--despite all of the dopamine pushing me to let an agent do it instead, saving energy for
the same reward? I do not know, we have the social media problem all over again.

The point of this project is to try to fully abstain from using LLMs, which I have already failed when
writing this rationale, as I thought it would be super cool to have the diagram above, but I was too
lazy to put the effort into fixing it when the aspect ratio broke. After all, why should I? An LLM can
do it for me. Well, at the very least, I will try to be honest about the usage, self-reporting with
comments and who knows, maybe I will manage to build this all myself.
